// Compile the exact CommonLib COM declarations used by the shipping DLL.
// Only the device factory is imported directly from the Windows SDK.
#include <cstdint>
#include <cstddef>
#include <array>
#include <string_view>
#include <limits>
#include <type_traits>
#include <bit>
#include <REX/W32/D3D11.h>
#pragma comment(lib,"d3d11.lib")
using namespace REX::W32;
extern "C" __declspec(dllimport) HRESULT __stdcall D3D11CreateDevice(
    IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, uint32_t, const D3D_FEATURE_LEVEL*, uint32_t,
    uint32_t, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);
static_assert(sizeof(D3D11_BUFFER_DESC)==24);
static_assert(sizeof(D3D11_MAPPED_SUBRESOURCE)==16);
#define ATELIER_DRIVER_REX
#include "driver.cpp"
