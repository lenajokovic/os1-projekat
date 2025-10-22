#ifndef OSPROJEKAT_CONSOLE_HPP
#define OSPROJEKAT_CONSOLE_HPP

#include "../h/Buffer.hpp"

class _console {
public:
    static _console& Instance();

    void _putc(char c);
    char _getc();

    static void handler();

private:
    _console();
    _console(const _console&) = delete;
    _console& operator=(const _console&) = delete;

    static _buffer* inputBuffer;
    static _buffer* outputBuffer;
};

#endif //OSPROJEKAT_CONSOLE_HPP
