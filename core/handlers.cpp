#include <cstddef>
#include <cstdint>
#include <cstring>

extern "C" {

extern std::uintptr_t _text_start;
extern std::uintptr_t _text_end;
extern std::uintptr_t _data_start;
extern std::uintptr_t _data_end;
extern std::uintptr_t _bss_start;
extern std::uintptr_t _bss_end;
extern std::uintptr_t _stack_start;
extern std::uintptr_t _stack_end;
void start();

void handle_reset() {

    std::ptrdiff_t data_size = (&_data_end - &_data_start) * sizeof(std::uintptr_t);
    std::memcpy(&_data_start, &_text_end, data_size);

    std::ptrdiff_t bss_size = (&_bss_end - &_bss_start) * sizeof(std::uintptr_t);
    std::memset(&_bss_start, 0, bss_size);

    start();
}


} // extern "C"
