#pragma once

// The Windows SDK ships "d3dkmthk.h" (plus "d3dkmdt.h") with the D3D thunk interfaces, but MinGW-w64, which the Zig build uses for the Windows GNU targets, declares none of them. The Zig build puts this directory on the include path, so a non-SDK toolchain gets a self-contained declaration of the adapter-type query used by "IsDisplayOnlyAdapter" in "Source/Creation/Creation.cpp". Layouts, values, and prototypes mirror "shared/d3dkmthk.h" from Windows SDK 10.0.26100; the MSVC and CMake builds keep using the SDK header.

#include <windows.h> // APIENTRY, LUID, UINT, VOID
#include <winternl.h> // NTSTATUS

typedef UINT D3DKMT_HANDLE;

typedef struct _D3DKMT_OPENADAPTERFROMLUID
{
    LUID AdapterLuid;
    D3DKMT_HANDLE hAdapter;
} D3DKMT_OPENADAPTERFROMLUID;

typedef enum _KMTQUERYADAPTERINFOTYPE
{
    KMTQAITYPE_ADAPTERTYPE = 15,
} KMTQUERYADAPTERINFOTYPE;

typedef struct _D3DKMT_QUERYADAPTERINFO
{
    D3DKMT_HANDLE hAdapter;
    KMTQUERYADAPTERINFOTYPE Type;
    VOID* pPrivateDriverData;
    UINT PrivateDriverDataSize;
} D3DKMT_QUERYADAPTERINFO;

typedef struct _D3DKMT_ADAPTERTYPE
{
    union
    {
        struct
        {
            UINT RenderSupported : 1;
            UINT DisplaySupported : 1;
            UINT SoftwareDevice : 1;
            UINT PostDevice : 1;
            UINT HybridDiscrete : 1;
            UINT HybridIntegrated : 1;
            UINT IndirectDisplayDevice : 1;
            UINT Paravirtualized : 1;
            UINT ACGSupported : 1;
            UINT SupportSetTimingsFromVidPn : 1;
            UINT Detachable : 1;
            UINT ComputeOnly : 1;
            UINT Prototype : 1;
            UINT RuntimePowerManagement : 1;
            UINT Reserved : 18;
        };
        UINT Value;
    };
} D3DKMT_ADAPTERTYPE;

typedef struct _D3DKMT_CLOSEADAPTER
{
    D3DKMT_HANDLE hAdapter;
} D3DKMT_CLOSEADAPTER;

#ifdef __cplusplus
extern "C" {
#endif

NTSTATUS APIENTRY D3DKMTOpenAdapterFromLuid(D3DKMT_OPENADAPTERFROMLUID* openAdapter);
NTSTATUS APIENTRY D3DKMTQueryAdapterInfo(const D3DKMT_QUERYADAPTERINFO* queryAdapterInfo);
NTSTATUS APIENTRY D3DKMTCloseAdapter(const D3DKMT_CLOSEADAPTER* closeAdapter);

#ifdef __cplusplus
}
#endif