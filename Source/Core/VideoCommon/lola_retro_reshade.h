// Lola Retro/ReShade source protocol
// SPDX-License-Identifier: MIT

#ifndef LOLA_RETRO_RESHADE_H
#define LOLA_RETRO_RESHADE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LOLA_RETRO_RESHADE_ABI_VERSION 1u
#define LOLA_RETRO_RESHADE_ADDON_NAME "lola-retro.addon64"

#if defined(_WIN32) && defined(LOLA_RETRO_RESHADE_EXPORTS)
#define LOLA_RETRO_RESHADE_API __declspec(dllexport)
#else
#define LOLA_RETRO_RESHADE_API
#endif

enum LolaRetroReShadeGraphicsApi
{
    LOLA_RETRO_RESHADE_API_UNKNOWN = 0,
    // resource_view is an ID3D11ShaderResourceView*. This is the only API supported by ABI v1.
    LOLA_RETRO_RESHADE_API_D3D11 = 1,
    // Reserved. Their resource view representation and synchronization contract are not defined yet.
    LOLA_RETRO_RESHADE_API_D3D12 = 2,
    LOLA_RETRO_RESHADE_API_VULKAN = 3,
    LOLA_RETRO_RESHADE_API_OPENGL = 4,
};

enum LolaRetroReShadeFrameFlags
{
    // The first texel row is the top of the picture. Without this flag it is the bottom.
    LOLA_RETRO_RESHADE_FRAME_TOP_LEFT = 1u << 0,
    // RGB values use the sRGB transfer function. The add-on binds resource_view_srgb when available.
    LOLA_RETRO_RESHADE_FRAME_SRGB = 1u << 1,
    // The console is in an interlaced mode. The texture is always a complete frame, never one field.
    LOLA_RETRO_RESHADE_FRAME_INTERLACED = 1u << 2,
    // With INTERLACED: the newest field of the frame is the bottom one.
    LOLA_RETRO_RESHADE_FRAME_BOTTOM_FIELD = 1u << 3,
};

// All sizes and the source rectangle are in texels. signal_width/signal_height describe the
// console mode before an emulator's internal-resolution multiplier; they may differ from the
// texture and source-rectangle sizes. For D3D11 the views must be D3D11_SRV_DIMENSION_TEXTURE2D
// (an array view cannot be bound to a ReShade FX sampler). The add-on holds a COM reference to each
// view until the next publish or clear, so the producer may release them at any time, but must not
// overwrite the texture before the next presentation has finished. Publish on the thread that
// presents.
typedef struct LolaRetroReShadeFrameV1
{
    uint32_t struct_size;
    uint32_t abi_version;
    uint64_t frame_index;

    uint32_t graphics_api;
    uint32_t flags;
    uint64_t resource_view;
    uint64_t resource_view_srgb;

    uint32_t texture_width;
    uint32_t texture_height;
    uint32_t source_x;
    uint32_t source_y;
    uint32_t source_width;
    uint32_t source_height;

    uint32_t signal_width;
    uint32_t signal_height;
    uint32_t frame_rate_numerator;
    uint32_t frame_rate_denominator;
    float pixel_aspect_ratio;
    uint32_t reserved[7];
} LolaRetroReShadeFrameV1;

typedef uint32_t (*LolaRetroReShadeGetAbiVersionFn)(void);
typedef int (*LolaRetroReShadePublishFrameV1Fn)(const LolaRetroReShadeFrameV1* frame);
typedef void (*LolaRetroReShadeClearSourceV1Fn)(void);

// These functions are exported by lola-retro.addon64. Producers should resolve them dynamically;
// ReShade and the add-on remain entirely optional dependencies.
LOLA_RETRO_RESHADE_API uint32_t LolaRetroReShadeGetAbiVersion(void);
LOLA_RETRO_RESHADE_API int LolaRetroReShadePublishFrameV1(const LolaRetroReShadeFrameV1* frame);
LOLA_RETRO_RESHADE_API void LolaRetroReShadeClearSourceV1(void);

#ifdef __cplusplus
}
#endif

#undef LOLA_RETRO_RESHADE_API

#endif
