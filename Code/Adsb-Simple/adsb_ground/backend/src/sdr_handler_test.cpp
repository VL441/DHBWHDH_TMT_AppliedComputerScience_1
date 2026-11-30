#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "sdr_handler.h"

namespace {
const char *kTestFilename = "/tmp/adsb_raw_source_test.bin";

class RawFileSourceTest : public ::testing::Test {
 protected:
  void TearDown() override { std::remove(kTestFilename); }
};
}  // namespace

TEST_F(RawFileSourceTest, PartialChunkMarksEndOfStream) {
  std::ofstream file(kTestFilename, std::ios::binary);
  ASSERT_TRUE(file);
  const std::vector<unsigned char> bytes = {1, 2, 3, 4, 5};
  file.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
  file.close();

  RawFileSource source(kTestFilename);
  ASSERT_TRUE(source.open());

  RawSampleChunk chunk;
  EXPECT_EQ(source.read(&chunk), RawSourceReadStatus::DATA);
  EXPECT_EQ(chunk.len, BUFFER_OVERLAP + bytes.size());
  EXPECT_TRUE(chunk.end_of_stream);
  EXPECT_EQ(source.read(&chunk), RawSourceReadStatus::END_OF_STREAM);
  source.close();
}

TEST_F(RawFileSourceTest, CompleteChunkPreservesOverlap) {
  std::ofstream file(kTestFilename, std::ios::binary);
  ASSERT_TRUE(file);
  std::vector<unsigned char> bytes(BUFFER_LEN);
  for (size_t i = 0; i < bytes.size(); ++i) {
    bytes[i] = static_cast<unsigned char>(i & 0xff);
  }
  file.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
  file.close();

  RawFileSource source(kTestFilename);
  ASSERT_TRUE(source.open());

  RawSampleChunk first;
  EXPECT_EQ(source.read(&first), RawSourceReadStatus::DATA);
  EXPECT_EQ(first.len, BUFFER_OVERLAP + BUFFER_LEN);
  EXPECT_FALSE(first.end_of_stream);
  EXPECT_EQ(source.read(&first), RawSourceReadStatus::END_OF_STREAM);
  source.close();
}

TEST(RawSourceTest, MissingFileDoesNotOpen) {
  RawFileSource source("/tmp/adsb_missing_source_file.bin");
  std::remove("/tmp/adsb_missing_source_file.bin");
  EXPECT_FALSE(source.open());
}

TEST(RawSourceTest, RtlCallbackNormalizesChunk) {
  RtlSdrSource source(2000000, 12, BUFFER_LEN);
  unsigned char bytes[] = {1, 2, 3, 4};
  RtlSdrSource::read_callback(bytes, sizeof(bytes), &source);

  RawSampleChunk chunk;
  EXPECT_EQ(source.read(&chunk), RawSourceReadStatus::DATA);
  EXPECT_EQ(chunk.len, BUFFER_OVERLAP + sizeof(bytes));
  EXPECT_FALSE(chunk.end_of_stream);
  source.close();
}
