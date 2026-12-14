#pragma once
#include <windows.h>
#include <wincrypt.h>
#include <cstring>

inline bool ValidPortableBlob(const DATA_BLOB* input, DATA_BLOB* output)
{
    if (input && output && (input->pbData || !input->cbData)) return true;
    SetLastError(ERROR_INVALID_PARAMETER);
    return false;
}

inline bool IsDpapiBlob(const DATA_BLOB& input)
{
    // Version 1 and the Windows DPAPI provider GUID in serialized byte order.
    constexpr BYTE header[] = {1,0,0,0,0xd0,0x8c,0x9d,0xdf,1,0x15,0xd1,0x11,
                               0x8c,0x7a,0,0xc0,0x4f,0xc2,0x97,0xeb};
    return input.cbData >= sizeof(header) && input.pbData &&
           std::memcmp(input.pbData, header, sizeof(header)) == 0;
}

inline BOOL CopyPortableBlob(const DATA_BLOB* input, DATA_BLOB* output)
{
    if (!ValidPortableBlob(input, output)) return FALSE;
    const DWORD size = input->cbData;
    auto* bytes = static_cast<BYTE*>(LocalAlloc(LMEM_FIXED, size ? size : 1));
    if (!bytes) {
        SetLastError(ERROR_OUTOFMEMORY);
        return FALSE;
    }
    if (size) std::memcpy(bytes, input->pbData, size);
    *output = {size, bytes};
    return TRUE;
}
