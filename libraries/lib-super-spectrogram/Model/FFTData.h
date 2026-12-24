/**********************************************************************

  Audacity: A Digital Audio Editor

  FFTData.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <cstddef>
#include <new>
#include <utility>

#include "fftw3.h"

class FFTWBuffer {
public:
   FFTWBuffer() = default;

   explicit FFTWBuffer(std::size_t size)
      : mData(fftw_alloc_complex(size)),
      mSize(size)
   {
      if (!mData)
         throw std::bad_alloc{};
   }

   ~FFTWBuffer()
   {
      reset();
   }

   FFTWBuffer(const FFTWBuffer&) = delete;
   FFTWBuffer& operator=(const FFTWBuffer&) = delete;

   FFTWBuffer(FFTWBuffer&& other) noexcept
      : mData(std::exchange(other.mData, nullptr)),
      mSize(std::exchange(other.mSize, 0))
   {
   }

   FFTWBuffer& operator=(FFTWBuffer&& other) noexcept
   {
      if (this != &other) {
         reset();
         mData = std::exchange(other.mData, nullptr);
         mSize = std::exchange(other.mSize, 0);
      }

      return *this;
   }

   fftw_complex* get() noexcept
   {
      return mData;
   }

   const fftw_complex* get() const noexcept
   {
      return mData;
   }

   fftw_complex& operator[](std::size_t index) noexcept
   {
      return mData[index];
   }

   const fftw_complex& operator[](std::size_t index) const noexcept
   {
      return mData[index];
   }

   explicit operator bool() const noexcept
   {
      return mData != nullptr;
   }

   std::size_t size() const noexcept
   {
      return mSize;
   }

   void reset() noexcept
   {
      if (mData)
         fftw_free(mData);

      mData = nullptr;
      mSize = 0;
   }

private:
   fftw_complex* mData = nullptr;
   std::size_t mSize = 0;
};

struct FFTData {
   FFTWBuffer signal;
   FFTWBuffer result;
   fftw_plan plan = nullptr;

   FFTData() = default;

   FFTData(const FFTData&) = delete;
   FFTData& operator=(const FFTData&) = delete;

   FFTData(FFTData&& other) noexcept
      : signal(std::move(other.signal)),
      result(std::move(other.result)),
      plan(std::exchange(other.plan, nullptr))
   {
   }

   FFTData& operator=(FFTData&& other) noexcept
   {
      if (this != &other) {
         if (plan)
            fftw_destroy_plan(plan);

         signal = std::move(other.signal);
         result = std::move(other.result);
         plan = std::exchange(other.plan, nullptr);
      }

      return *this;
   }

   ~FFTData()
   {
      if (plan)
         fftw_destroy_plan(plan);
   }
};

