#pragma once

#define INITGUID
#include <initguid.h>
#include <d3d12.h>
#include <d3d12sdklayers.h>
#include <d3d12video.h>
#include <dxguids/dxguids.h>

// D3D12 Memory Allocator 3.3.0 queries ID3D12DeviceConfiguration::GetDesc() with the value-returning COM signature, which d3d12.h declares for MSVC only. Other Windows toolchains get the out-parameter form, so hide the interface marker and let D3D12MA fall back to the legacy feature queries, as 3.2.0 did. This header is force-included into every D3D12 translation unit, so the marker is gone before "MemoryAllocatorD3D12.h" pulls in "D3D12MemAlloc.cpp".
#if !defined(_MSC_VER) && defined(_WIN32)
#    undef __ID3D12DeviceConfiguration_INTERFACE_DEFINED__
#endif
