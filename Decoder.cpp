#include <cstdint>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cctype>

static std::vector<uint8_t> base64_decode(const std::string& s) {
    static int8_t T[256];
    static bool init = false;
    if (!init) {
        std::fill(std::begin(T), std::end(T), int8_t{-1});
        for (int i = 'A'; i <= 'Z'; ++i) T[i] = int8_t(i - 'A');
        for (int i = 'a'; i <= 'z'; ++i) T[i] = int8_t(i - 'a' + 26);
        for (int i = '0'; i <= '9'; ++i) T[i] = int8_t(i - '0' + 52);
        T[static_cast<unsigned char>('+')] = 62;
        T[static_cast<unsigned char>('/')] = 63;
        init = true;
    }

    std::vector<uint8_t> out;
    int val = 0, valb = -8;

    for (unsigned char c : s) {
        if (std::isspace(c)) continue;
        if (c == '=') break;
        int8_t d = T[c];
        if (d < 0) continue;
        val = (val << 6) | d;
        valb += 6;
        if (valb >= 0) {
            out.push_back(uint8_t((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

static void xor_inplace(std::vector<uint8_t>& buf) {
    static constexpr uint8_t key[4] = { 0x26, 0x07, 0x43, 0x73 };
    for (size_t i = 0; i < buf.size(); ++i) {
        buf[i] ^= key[i & 3];
    }
}

static std::string to_hex(const uint8_t* data, size_t len) {
    std::ostringstream oss;
    oss << std::hex << std::nouppercase;
    for (size_t i = 0; i < len; ++i) {
        oss << std::setw(2) << std::setfill('0') << int(data[i]);
    }
    return oss.str();
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string input;
    std::getline(std::cin, input);

    auto buf = base64_decode(input);
    xor_inplace(buf);

    std::cout << "hex: " << to_hex(buf.data(), buf.size()) << "\n";
    std::cout << "plain: ";
    std::cout.write(reinterpret_cast<const char*>(buf.data()), std::streamsize(buf.size()));
    std::cout << "\n";

    return 0;
}