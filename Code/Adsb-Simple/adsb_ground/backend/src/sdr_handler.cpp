#include "sdr_handler.h"

#include <stdio.h>

#include <algorithm>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <utility>

#include "rtl-sdr.h"

namespace {
rtlsdr_dev_t *init_rtlsdr(uint32_t center_frequency,
                          uint32_t sample_rate) {
  char vendor[256], product[256], serial[256];
  int device_count = rtlsdr_get_device_count();
  printf("Number of rtl-sdr devices found: %i\n", device_count);

  for (int i = 0; i < device_count; i++)
  {
    rtlsdr_get_device_usb_strings(i, vendor, product, serial);
    printf("Vendor: %s\n", vendor);
    printf("Product: %s\n", product);
    printf("Serial: %s\n", serial);
  }

  rtlsdr_dev_t *dev = nullptr;
  if (device_count > 0)
  {
    rtlsdr_open(&dev, 0);
    rtlsdr_set_tuner_gain_mode(dev, 1);
    int gains[100];
    int n_gain_values;
    n_gain_values = rtlsdr_get_tuner_gains(dev, gains);
    int max_gain = gains[n_gain_values - 1];
    printf("Setting max gain value: %i\n", max_gain);
    rtlsdr_set_tuner_gain(dev, max_gain);
    rtlsdr_set_freq_correction(dev, 0);
    rtlsdr_set_center_freq(dev, center_frequency);
    rtlsdr_set_sample_rate(dev, sample_rate);
    rtlsdr_reset_buffer(dev);
    printf("Tuner gain at: %i\n", rtlsdr_get_tuner_gain(dev));
  }
  return dev;
}
}

RawFileSource::RawFileSource(std::string filename)
    : filename_(std::move(filename)) {}

bool RawFileSource::open() {
  file_.open(filename_, std::ios::binary);
  if (!file_) {
    std::cerr << "Cannot open file: " << filename_ << std::endl;
    return false;
  }
  return true;
}

RawSourceReadStatus RawFileSource::read(RawSampleChunk *chunk) {
  if (!file_.is_open() || eof_reported_) {
    return RawSourceReadStatus::END_OF_STREAM;
  }

  chunk->data.fill(0);
  std::copy(overlap_.begin(), overlap_.end(), chunk->data.begin());

  file_.read(reinterpret_cast<char *>(chunk->data.data() + BUFFER_OVERLAP),
             BUFFER_LEN);
  std::streamsize bytes_read = file_.gcount();

  if (bytes_read == 0) {
    eof_reported_ = true;
    return RawSourceReadStatus::END_OF_STREAM;
  }

  chunk->len = BUFFER_OVERLAP + static_cast<size_t>(bytes_read);
  chunk->end_of_stream = bytes_read < BUFFER_LEN;
  std::copy(chunk->data.end() - BUFFER_OVERLAP, chunk->data.end(),
            overlap_.begin());

  if (chunk->end_of_stream) {
    eof_reported_ = true;
  }
  return RawSourceReadStatus::DATA;
}

void RawFileSource::close() {
  if (file_.is_open()) {
    file_.close();
  }
}

RtlSdrSource::RtlSdrSource(int sample_frequency,
                           int n_buffers,
                           size_t buffer_len)
    : sample_frequency_(sample_frequency),
      n_buffers_(n_buffers),
      buffer_len_(buffer_len) {}

RtlSdrSource::~RtlSdrSource() { close(); }

bool RtlSdrSource::open() {
  dev_ = init_rtlsdr(1090000000,
                     static_cast<uint32_t>(sample_frequency_));
  if (dev_ == nullptr) {
    std::cerr << "Cannot open RTL-SDR device" << std::endl;
    return false;
  }
  closed_ = false;
  return true;
}

void RtlSdrSource::run_async() {
  if (dev_ == nullptr) {
    return;
  }
  int status = rtlsdr_read_async(dev_, RtlSdrSource::read_callback, this,
                                 n_buffers_, buffer_len_);
  if (status != 0) {
    std::unique_lock<std::mutex> lock(mutex_);
    closed_ = true;
    data_ready_.notify_all();
  }
}

RawSourceReadStatus RtlSdrSource::read(RawSampleChunk *chunk) {
  if (dev_ == nullptr) {
    std::unique_lock<std::mutex> lock(mutex_);
    if (queued_chunks_.empty()) {
      return RawSourceReadStatus::END_OF_STREAM;
    }
    *chunk = queued_chunks_.front();
    queued_chunks_.pop_front();
    return RawSourceReadStatus::DATA;
  }

  if (!async_thread_.joinable()) {
    async_thread_ = std::thread(&RtlSdrSource::run_async, this);
  }

  std::unique_lock<std::mutex> lock(mutex_);
  data_ready_.wait(lock, [this] { return !queued_chunks_.empty() || closed_; });
  if (queued_chunks_.empty()) {
    return RawSourceReadStatus::END_OF_STREAM;
  }
  *chunk = queued_chunks_.front();
  queued_chunks_.pop_front();
  return RawSourceReadStatus::DATA;
}

void RtlSdrSource::read_callback(unsigned char *buf, u_int32_t len,
                                 void *ctx) {
  auto *source = static_cast<RtlSdrSource *>(ctx);
  std::unique_lock<std::mutex> lock(source->mutex_);
  if (source->closed_) {
    return;
  }

  RawSampleChunk chunk;
  chunk.data.fill(0);
  std::copy(source->overlap_.begin(), source->overlap_.end(),
            chunk.data.begin());
  size_t copied = std::min(static_cast<size_t>(len),
                           static_cast<size_t>(BUFFER_LEN));
  std::copy(buf, buf + copied,
            chunk.data.begin() + BUFFER_OVERLAP);
  chunk.len = BUFFER_OVERLAP + copied;
  chunk.end_of_stream = false;
  std::copy(chunk.data.end() - BUFFER_OVERLAP,
            chunk.data.end(), source->overlap_.begin());
  source->queued_chunks_.push_back(chunk);
  source->data_ready_.notify_one();
}

void RtlSdrSource::close() {
  rtlsdr_dev_t *dev = dev_;
  if (dev != nullptr) {
    rtlsdr_cancel_async(dev);
  }
  {
    std::unique_lock<std::mutex> lock(mutex_);
    closed_ = true;
    data_ready_.notify_all();
  }
  if (async_thread_.joinable()) {
    async_thread_.join();
  }
  if (dev != nullptr) {
    rtlsdr_close(dev);
    dev_ = nullptr;
  }
}
