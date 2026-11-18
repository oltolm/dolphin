// Optional Windows client for the Lola Retro/ReShade source protocol
// SPDX-License-Identifier: MIT

#ifndef LOLA_RETRO_RESHADE_CLIENT_H
#define LOLA_RETRO_RESHADE_CLIENT_H

#include <windows.h>

#include "lola_retro_reshade.h"

typedef struct LolaRetroReShadeClient
{
    HMODULE module;
    LolaRetroReShadePublishFrameV1Fn publish_frame;
    LolaRetroReShadeClearSourceV1Fn clear_source;
} LolaRetroReShadeClient;

static inline int LolaRetroReShadeClientConnect(LolaRetroReShadeClient* client)
{
    if (client == NULL)
        return 0;

    // Resolved on every call: ReShade unloads add-ons with its last device, so a remembered
    // pointer can outlive the add-on.
    client->module = NULL;
    client->publish_frame = NULL;
    client->clear_source = NULL;

    HMODULE module = GetModuleHandleW(L"lola-retro.addon64");
    if (module == NULL)
        return 0;

    LolaRetroReShadeGetAbiVersionFn get_version = (LolaRetroReShadeGetAbiVersionFn)(void*)
        GetProcAddress(module, "LolaRetroReShadeGetAbiVersion");
    LolaRetroReShadePublishFrameV1Fn publish = (LolaRetroReShadePublishFrameV1Fn)(void*)
        GetProcAddress(module, "LolaRetroReShadePublishFrameV1");
    LolaRetroReShadeClearSourceV1Fn clear = (LolaRetroReShadeClearSourceV1Fn)(void*)
        GetProcAddress(module, "LolaRetroReShadeClearSourceV1");
    if (get_version == NULL || publish == NULL || clear == NULL ||
        get_version() != LOLA_RETRO_RESHADE_ABI_VERSION)
    {
        return 0;
    }

    client->module = module;
    client->publish_frame = publish;
    client->clear_source = clear;
    return 1;
}

static inline int LolaRetroReShadeClientPublish(LolaRetroReShadeClient* client,
                                                const LolaRetroReShadeFrameV1* frame)
{
    return LolaRetroReShadeClientConnect(client) ? client->publish_frame(frame) : 0;
}

static inline void LolaRetroReShadeClientClear(LolaRetroReShadeClient* client)
{
    if (LolaRetroReShadeClientConnect(client))
        client->clear_source();
}

#endif
