#include <array>
#include <cstdint>

extern "C" {

// ISRs

extern void handle_reset();

void default_handler() { while (1); };
[[gnu::weak, gnu::alias("default_handler")]] void handle_nmi();
[[gnu::weak, gnu::alias("default_handler")]] void handle_hard_fault();
[[gnu::weak, gnu::alias("default_handler")]] void handle_mem_mgmt_fault();
[[gnu::weak, gnu::alias("default_handler")]] void handle_bus_fault();
[[gnu::weak, gnu::alias("default_handler")]] void handle_usage_fault();
[[gnu::weak, gnu::alias("default_handler")]] void handle_sv_call();
[[gnu::weak, gnu::alias("default_handler")]] void handle_debug_monitor();
[[gnu::weak, gnu::alias("default_handler")]] void handle_pend_sv();
[[gnu::weak, gnu::alias("default_handler")]] void handle_systick();

// IVT

union IVTEntry {
    const void* mPtr;
    void (*mFuncPtr)();

    constexpr IVTEntry () : mPtr(nullptr) {}
    constexpr IVTEntry (void* aPtr) : mPtr(aPtr) {}
    constexpr IVTEntry (std::nullptr_t aPtr) : mPtr(aPtr) {}
    constexpr IVTEntry (void (*aFuncPtr)())  : mFuncPtr(aFuncPtr) {}
};

constexpr std::size_t kSysVectorSlots = 16;
constexpr std::size_t kIRQCount = 86;
constexpr std::nullptr_t reserved = nullptr;
extern std::uintptr_t _stack_end;

[[gnu::used, gnu::section(".ivt")]]
const std::array<IVTEntry, kSysVectorSlots + kIRQCount> ivt = {
    &_stack_end,
    &handle_reset,
    handle_nmi,
    handle_hard_fault,
    handle_mem_mgmt_fault,
    handle_bus_fault,
    handle_usage_fault,
    reserved,
    reserved,
    reserved,
    reserved,
    handle_sv_call,
    handle_debug_monitor,
    reserved,
    handle_pend_sv,
    handle_systick
};

} // extern "C"
