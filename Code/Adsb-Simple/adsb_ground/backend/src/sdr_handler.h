#ifndef ADSBOOST_SDR_HANDLER_H_
#define ADSBOOST_SDR_HANDLER_H_

#include <array>
#include <condition_variable>
#include <deque>
#include <fstream>
#include <mutex>
#include <thread>
#include <string>

#include "config.h"
#include "rtl-sdr.h"
#include "stddef.h"

struct RawSampleChunk {
  std::array<unsigned char, BUFFER_LEN + BUFFER_OVERLAP> data;
  size_t len = 0;
  bool end_of_stream = false;
};

enum class RawSourceReadStatus {
  DATA,
  END_OF_STREAM,
  ERROR,
};

class RawSampleSource {
 public:
  virtual ~RawSampleSource() = default;
  virtual bool open() = 0;
  virtual RawSourceReadStatus read(RawSampleChunk *chunk) = 0;
  virtual void close() = 0;
};

class RawFileSource : public RawSampleSource {
 public:
  explicit RawFileSource(std::string filename);
  bool open() override;
  RawSourceReadStatus read(RawSampleChunk *chunk) override;
  void close() override;

 private:
  std::string filename_;
  std::ifstream file_;
  std::array<unsigned char, BUFFER_OVERLAP> overlap_{};
  bool eof_reported_ = false;
};

class RtlSdrSource : public RawSampleSource {
 public:
  RtlSdrSource(int sample_frequency, int n_buffers, size_t buffer_len);
  ~RtlSdrSource() override;
  bool open() override;
  RawSourceReadStatus read(RawSampleChunk *chunk) override;
  void close() override;
  static void read_callback(unsigned char *buf, u_int32_t len, void *ctx);

 private:
  int sample_frequency_;
  int n_buffers_;
  size_t buffer_len_;
  rtlsdr_dev_t *dev_ = nullptr;
  std::thread async_thread_;
  std::mutex mutex_;
  std::condition_variable data_ready_;
  std::deque<RawSampleChunk> queued_chunks_;
  bool closed_ = false;
  std::array<unsigned char, BUFFER_OVERLAP> overlap_{};

  void run_async();
};

#endif  // ADSBOOST_SDR_HANDLER_H_