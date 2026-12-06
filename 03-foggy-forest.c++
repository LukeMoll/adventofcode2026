#include <cstdint>
#include <set>
#include <fstream>
#include <sstream>
#include <print>
#include <array>
#include <filesystem>

using Coord_Type = std::pair<uint16_t, uint16_t>;

using Map_Type = struct {
    uint16_t width;
    uint16_t height;
    std::set<Coord_Type> coords;
};

Map_Type parseMap(std::istream& input_stream)
{
    uint16_t y = 0;
    std::string line;

    std::set<Coord_Type> coords {};
    

    while (std::getline(input_stream, line))
    {
        size_t x = 0;
        while ((x = line.find('#', x)) != std::string::npos)
        {
            coords.insert({x,y});
            x++;
        }        
        y++;
    }

    return {
        .width = line.length(),
        .height = y,
        .coords = coords
    };
}

uint16_t countSquares(const Map_Type& map)
{
    uint16_t squares = 0;
    for (const auto [x,y] : map.coords)
    {
        if (x == map.width - 1 || y == map.height - 1)
        {
            continue;
            // top-left corner of a square can't be on the left or bottom edge
        }

        // Check a square
        for (uint16_t n=x+1; n<map.width; n++)
        {
            if (map.coords.contains({n, y}))
            {
                const auto m = y + (n-x);
                if (map.coords.contains({x,m}) && map.coords.contains({n,m}))
                {
                    squares++;
                }
            }
        }
    }

    return squares;
}

using Example_Type = std::pair<std::string, uint16_t>;

int main(void)
{
    std::filesystem::path input {"input/day03.txt"};

    Example_Type eg4 {
        "#.###\n"
        ".##.#\n"
        "##.##\n"
        ".#.#.\n"
        ".##.#", 1
    };

    Example_Type eg7 {
        "#...#..\n"
        ".......\n"
        "..#...#\n"
        ".......\n"
        "#...#..\n"
        ".......\n"
        "..#...#", 2
    };

    Example_Type eg10 {
        "#####\n"
        "#####\n"
        "#####\n"
        "#####\n"
        "#####", 30
    };

    std::println("Examples:");
    for (const auto& eg : {eg4, eg7, eg10}) 
    {
        std::istringstream iss {eg.first};
        const auto map = parseMap(iss);
        std::println("{}", eg.first);
        std::println("{}x{}", map.width, map.height);
        std::println("{} squares (expected {})", countSquares(map), eg.second);
        std::println();
    }

    std::ifstream ifstream {input};
    const auto map = parseMap(ifstream);
    std::println("Part 1: {} squares", countSquares(map));
}