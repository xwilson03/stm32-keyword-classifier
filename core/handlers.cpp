#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

extern "C" {

extern std::uintptr_t _init_array_start;
extern std::uintptr_t _init_array_end;
extern std::uintptr_t _data_load;
extern std::uintptr_t _data_start;
extern std::uintptr_t _data_end;
extern std::uintptr_t _bss_start;
extern std::uintptr_t _bss_end;
[[noreturn]] void start();

[[noreturn]]
void handle_reset() {

    std::ptrdiff_t data_size = (&_data_end - &_data_start) * sizeof(std::uintptr_t);
    std::memcpy(&_data_start, &_data_load, data_size);

    std::ptrdiff_t bss_size = (&_bss_end - &_bss_start) * sizeof(std::uintptr_t);
    std::memset(&_bss_start, 0, bss_size);

    using InitFunc = void (*)();
    auto first = reinterpret_cast<const InitFunc*>(&_init_array_start);
    auto last  = reinterpret_cast<const InitFunc*>(&_init_array_end);

    const std::span<const InitFunc> init_funcs (first, last);
    for (const auto init_func : init_funcs) init_func();

    start();
}


} // extern "C"
