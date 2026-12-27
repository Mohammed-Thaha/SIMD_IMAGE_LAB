#undef HWY_TARGET_INCLUDE
#define HWY_TARGET_INCLUDE "src/using_highway.cpp"

#include "hwy/foreach_target.h"
#include "hwy/highway.h"

#include <cstddef>
#include <cstdint>

HWY_BEFORE_NAMESPACE();

namespace grayscale {
namespace HWY_NAMESPACE {

namespace hn = hwy::HWY_NAMESPACE;

constexpr uint16_t kR = 77;   // 0.299 * 256
constexpr uint16_t kG = 150;  // 0.587 * 256
constexpr uint16_t kB = 29;   // 0.114 * 256

void ConvertGrayTarget(uint8_t* HWY_RESTRICT image, size_t pixel_count) {
  const hn::ScalableTag<uint8_t> d8;
  const hn::RepartitionToWide<decltype(d8)> d16;
  const size_t N = hn::Lanes(d8);

  const auto wr = hn::Set(d16, kR);
  const auto wg = hn::Set(d16, kG);
  const auto wb = hn::Set(d16, kB);

  auto gray16 = [&](auto r, auto g, auto b) {
    auto acc = hn::Mul(r, wr);
    acc = hn::MulAdd(g, wg, acc);
    acc = hn::MulAdd(b, wb, acc);
    return hn::ShiftRight<8>(acc);
  };

  size_t i = 0;
  for (; i + N <= pixel_count; i += N) {
    uint8_t* p = image + i * 3;

    hn::VFromD<decltype(d8)> r, g, b;
    hn::LoadInterleaved3(d8, p, r, g, b);

    const auto lo = gray16(hn::PromoteLowerTo(d16, r),
                           hn::PromoteLowerTo(d16, g),
                           hn::PromoteLowerTo(d16, b));
    const auto hi = gray16(hn::PromoteUpperTo(d16, r),
                           hn::PromoteUpperTo(d16, g),
                           hn::PromoteUpperTo(d16, b));

    const auto gray = hn::OrderedTruncate2To(d8, lo, hi);

    hn::StoreInterleaved3(gray, gray, gray, d8, p);
  }

  for (; i < pixel_count; ++i) {
    uint8_t* p = image + i * 3;
    const uint8_t v = static_cast<uint8_t>((kR * p[0] + kG * p[1] + kB * p[2]) >> 8);
    p[0] = p[1] = p[2] = v;
  }
}

}  // namespace HWY_NAMESPACE
}  // namespace grayscale

HWY_AFTER_NAMESPACE();

#if HWY_ONCE

#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace grayscale {

HWY_EXPORT(ConvertGrayTarget);

void ConvertGray(uint8_t* image, size_t count) {
  HWY_DYNAMIC_DISPATCH(ConvertGrayTarget)(image, count);
}

}  // namespace grayscale

int main() {
  int width, height, channels;
  unsigned char* image =
      stbi_load(IMAGE_DIR "/natural.jpg", &width, &height, &channels, 3);
  if (!image) {
    std::cerr << "Image loading failed: " << stbi_failure_reason() << '\n';
    return 1;
  }

  const size_t count = static_cast<size_t>(width) * height;
  const size_t bytes = count * 3;

  // Benchmark: warm-up + best of N on a fresh copy each time.
  std::vector<uint8_t> work(image, image + bytes);
  grayscale::ConvertGray(work.data(), count);  // warm-up (dispatch init, page faults)

  double best = 1e30;
  for (int iter = 0; iter < 50; ++iter) {
    std::copy(image, image + bytes, work.begin());
    const auto start = std::chrono::steady_clock::now();
    grayscale::ConvertGray(work.data(), count);
    const auto end = std::chrono::steady_clock::now();
    best = std::min(best,
                    std::chrono::duration<double, std::milli>(end - start).count());
  }
  std::cout << "Highway grayscale time (best of 50): " << best << " ms\n";

  const int success = stbi_write_png(IMAGE_DIR "/grayscale_highway.png", width,
                                     height, 3, work.data(), width * 3);
  stbi_image_free(image);
  return success ? 0 : 1;
}

#endif
