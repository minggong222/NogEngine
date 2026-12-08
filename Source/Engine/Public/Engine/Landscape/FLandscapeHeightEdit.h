/**
 * @file FLandscapeHeightEdit.h
 * @brief 스컬프트 중 높이 샘플을 읽고 쓰며 수정 영역을 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Landscape/FLandscapeHeightmapRegion.h"

#include <cstdint>

namespace Engine {
    class ALandscape;
    class FLandscapeHeightmapSource;

    class FLandscapeHeightEdit {
    private:
        friend class ALandscape;

    private:
        FLandscapeHeightEdit(Engine::ALandscape& Landscape, const Engine::FLandscapeHeightmapSource* Source, Int32 SizeX, Int32 SizeY, bool FlipY);

    public:
        Int32 GetSizeX() const;
        Int32 GetSizeY() const;
        float ReadHeight(std::int64_t X, std::int64_t Y) const;
        void AddHeight(Int32 X, Int32 Y, double Delta);
        void BlendHeight(Int32 X, Int32 Y, double TargetHeight, double Alpha);

    private:
        void ModifyHeight(Int32 X, Int32 Y, double Amount, const double* TargetHeight);
        bool Flush();

    private:
        Engine::ALandscape& mLandscape;
        const Engine::FLandscapeHeightmapSource* mSource{};
        Engine::FLandscapeHeightEncoding mEncoding{};
        Int32 mSizeX{};
        Int32 mSizeY{};
        bool mFlipY{};
        Int32 mMinX{};
        Int32 mMinY{};
        Int32 mMaxX{-1};
        Int32 mMaxY{-1};
    };
}
