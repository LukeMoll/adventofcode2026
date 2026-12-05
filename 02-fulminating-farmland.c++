#include <filesystem>
#include <fstream>
#include <sstream>
#include <print>

using Color_Type = unsigned char;

enum Color : Color_Type {
    RED = 0,
    ORANGE = 1,
    YELLOW = 2,
    GREEN = 3,
    BLUE = 4,
    VIOLET = 5
};

static Color fromChar(const char c) {
    switch(c) {
        case 'r': return RED;
        case 'o': return ORANGE;
        case 'y': return YELLOW;
        case 'g': return GREEN;
        case 'b': return BLUE;
        case 'v': return VIOLET;
        default:
            throw std::invalid_argument("Unexpected char");
    }
}

static unsigned part1(std::istream& input_stream)
{
    int distance = 0;

    Color_Type currentColor = RED;

    while (true)
    {
        char c = 0;
        input_stream >> c;
        if (input_stream.eof()) {
            break;
        }
        const Color col {fromChar(c)};

        int advance = col - currentColor;
        if (advance <= 0) {advance += 6;}

        distance += advance;
        currentColor = distance % 6;
    }

    return distance;
}

int main(void) {
    const std::filesystem::path input {"input/day02.txt"};

    std::pair<std::istringstream, unsigned> eg1 {"obbvb", 16};
    std::pair<std::istringstream, unsigned> eg2 {"roygbv", 11};
    std::pair<std::istringstream, unsigned> eg3 {"vbgyor", 30};
    std::pair<std::istringstream, unsigned> eg4 {"vvvvvv", 35};

    std::println("Examples:");
    std::println("{} (expected {})", part1(eg1.first), eg1.second);
    std::println("{} (expected {})", part1(eg2.first), eg2.second);
    std::println("{} (expected {})", part1(eg3.first), eg3.second);
    std::println("{} (expected {})", part1(eg4.first), eg4.second);
    std::println();

    std::ifstream ifstream {input};
    std::println("Part 1: {}", part1(ifstream));    
}