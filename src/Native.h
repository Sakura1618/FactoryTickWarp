#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <string_view>

namespace native {

template <class T>
T Read(const void* object, std::uintptr_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, sizeof(value));
    return value;
}

template <class T>
void Write(void* object, std::uintptr_t offset, const T& value) {
    std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, sizeof(value));
}

template <class T>
T Address(HMODULE module, std::uintptr_t rva) {
    return reinterpret_cast<T>(reinterpret_cast<std::uintptr_t>(module) + rva);
}

// A borrowed FString. Pass only to calls taking const FString&.
struct String {
    const wchar_t* data;
    int count;
    int capacity;

    explicit String(std::wstring_view value) : data(value.data()),
        count(value.empty() ? 0 : static_cast<int>(value.size()) + 1), capacity(count) {}

    std::wstring_view View() const {
        return data && count > 0 && count <= capacity ?
            std::wstring_view(data, static_cast<std::size_t>(count - 1)) : std::wstring_view{};
    }
};

struct Color { float r, g, b, a; };

struct ObjectArray {
    void* const* data;
    int count;
    int capacity;

    bool Valid() const { return count >= 0 && count <= capacity && (!count || data); }
};

inline HMODULE Module(const wchar_t* leaf) {
    wchar_t name[128]{};
    swprintf_s(name, L"FactoryGameSteam-%ls-Win64-Shipping.dll", leaf);
    return GetModuleHandleW(name);
}

inline bool MatchesImage(HMODULE image, std::string_view expected) {
    if (!image) return false;
    const auto* base = reinterpret_cast<const std::uint8_t*>(image);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE || nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
        return false;
    }
    const auto size = nt->OptionalHeader.SizeOfImage;
    const auto table = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    if (!table.VirtualAddress || table.VirtualAddress >= size || table.Size > size - table.VirtualAddress) {
        return false;
    }
    const auto* entries = reinterpret_cast<const IMAGE_DEBUG_DIRECTORY*>(base + table.VirtualAddress);
    for (unsigned index = 0; index < table.Size / sizeof(*entries); ++index) {
        const auto& entry = entries[index];
        if (entry.Type != IMAGE_DEBUG_TYPE_CODEVIEW || entry.SizeOfData < 24 ||
            size < 24 || entry.AddressOfRawData > size - 24) continue;
        const auto* record = base + entry.AddressOfRawData;
        if (std::memcmp(record, "RSDS", 4) != 0) continue;
        char actual[40];
        constexpr char hex[] = "0123456789abcdef";
        for (unsigned byte = 0; byte < 20; ++byte) {
            actual[2 * byte] = hex[record[byte + 4] >> 4];
            actual[2 * byte + 1] = hex[record[byte + 4] & 15];
        }
        return std::string_view(actual, sizeof(actual)) == expected;
    }
    return false;
}

inline double Now() {
    static const double frequency = [] {
        LARGE_INTEGER value{};
        QueryPerformanceFrequency(&value);
        return static_cast<double>(value.QuadPart);
    }();
    LARGE_INTEGER counter{};
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) / frequency;
}

// The Win64 IModuleInterface layout for this engine build.
class ModuleInterface {
public:
    virtual ~ModuleInterface() = default;
    virtual void StartupModule() = 0;
    virtual void PreUnloadCallback() {}
    virtual void PostLoadCallback() {}
    virtual void ShutdownModule() = 0;
    virtual bool SupportsDynamicReloading() { return false; }
    virtual bool SupportsAutomaticShutdown() { return true; }
    virtual bool IsGameModule() const { return false; }
};

using Alloc = void* (*)(std::size_t, std::uint32_t);
using Free = void (*)(void*);

}  // namespace native
