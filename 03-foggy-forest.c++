#include <cstdint>
#include <set>
#include <fstream>
#include <sstream>
#include <print>
#include <array>
#include <vector>
#include <filesystem>

using Coord_Type = std::pair<uint16_t, uint16_t>;

using ThreeCoords = std::tuple<Coord_Type, Coord_Type, Coord_Type>;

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
    for (const auto& [x,y] : map.coords)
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

void getPossibleCorners(const Map_Type& map, const uint16_t x1, const uint16_t y1, std::vector<ThreeCoords>& corners)
{
    corners.clear();
    const Coord_Type c1 {x1,y1};

    for (const auto c2 : map.coords) {
        if (c2.first <= c1.first || c2.second < c1.second)
        {
            continue;
        }
        if (map.width <= c2.first || map.height <= c2.second)
        {
            continue;
        }

        // (C2 - C1) * rotation 90deg ACW (0 1 / -1 0) 
        const Coord_Type c1c3  {c1.second - c2.second, c2.first - c1.first};
        const Coord_Type c3    {c1.first + c1c3.first, c1.second + c1c3.second};
        const Coord_Type c4    {c2.first + c1c3.first, c2.second + c1c3.second};

        if (c2 == c3 || c3 == c4) {
            continue;
        }

        corners.push_back({c2,c3,c4});
    }
}


uint16_t countRotatedSquared(const Map_Type& map)
{
    uint16_t squares = 0;
    std::vector<ThreeCoords> otherCorners {};
    for (const auto& [x,y] : map.coords)
    {
        /*
         Probably easiest to test on the bottom-right corner this time.
         To generate candidate runs, we could use a coroutine
         For now, just "out" it into a container reference.
         */
        getPossibleCorners(map, x, y, otherCorners);
        for (const auto& [c2,c3,c4] : otherCorners)
        {
            if( map.coords.contains(c2) &&
                map.coords.contains(c3) &&
                map.coords.contains(c4)) {
                squares++;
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

    std::println("Part 1:");
    std::println(" Examples:");
    for (const auto& eg : {eg4, eg7, eg10}) 
    {
        std::istringstream iss {eg.first};
        const auto map = parseMap(iss);
        std::println("{}", eg.first);
        std::println(" {}x{}", map.width, map.height);
        std::println(" {} squares (expected {})", countSquares(map), eg.second);
        std::println();
    }

    std::ifstream ifstream {input};
    const auto map = parseMap(ifstream);
    std::println(" Answer: {} squares", countSquares(map));
    std::println();

    std::println("Part 2:");

    std::println(" Examples:");

    Example_Type eg14 {
        "....#..\n"
        ".......\n"
        "#......\n"
        ".......\n"
        "......#\n"
        ".......\n"
        "..#....", 1
    };

    Example_Type eg15 {
        "#..#..#\n"
        ".......\n"
        ".......\n"
        "#..#..#\n"
        ".......\n"
        ".......\n"
        "#..#..#", 6
    };

    Example_Type eg16 {
        "..#....\n"
        "....#..\n"
        ".#....#\n"
        "...#...\n"
        "#....#.\n"
        "..#....\n"
        "....#..", 6
    };

    Example_Type eg17 {
        "#.###\n"
        ".##.#\n"
        "##.##\n"
        ".#.#.\n"
        ".##.#", 5
    };

    Example_Type eg18 {
        "#######\n"
        "#######\n"
        "#######\n"
        "#######\n"
        "#######\n"
        "#######\n"
        "#######", 196
    };

    std::println("Examples:");
    const auto egs = {
        eg14,
        eg15,
        eg16,
        eg17,
    };
    for (const auto& eg : egs) 
    {
        std::istringstream iss {eg.first};
        const auto map = parseMap(iss);
        std::println("{}", eg.first);
        std::println(" {}x{}", map.width, map.height);
        std::println(" {} squares (expected {})", countRotatedSquared(map), eg.second);
        std::println();
    }

    std::println(" Answer: {} squares", countRotatedSquared(map));
}