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


// When a calculation would result in a non-integer coordinate
class OffGridError : std::exception {};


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

std::pair<Coord_Type, Coord_Type> getOtherCorners(const Coord_Type c1, const Coord_Type c3)
{
    // we could really do with some vector types :/

    Coord_Type diagonal {c3.first - c1.first, c3.second - c1.second};

    if (diagonal.first % 2 != 0 || diagonal.second % 2 != 0)
    {
        // throw  something here
        // probably just inline this and `continue` instead.
        throw OffGridError();
    }

    Coord_Type halfDiag {diagonal.first / 2, diagonal.second / 2 };


    // vector from c1 -> c2
    // halfDiag + halfDiag.swap()
    Coord_Type c1c2 {halfDiag.first + halfDiag.second, halfDiag.first + halfDiag.second};
    // vector from c1 -> c4
    // halfDiag - halfDiag.swap()
    Coord_Type c1c4 {halfDiag.first - halfDiag.second, halfDiag.second - halfDiag.first};

    Coord_Type c2 {c1.first + c1c2.first, c1.second + c1c2.second};
    Coord_Type c4 {c1.first + c1c4.first, c1.second + c1c4.second};
    return {c2, c4};
}

void getPossibleCorners(const Map_Type& map, const uint16_t x1, const uint16_t y1, std::vector<ThreeCoords>& corners)
{
    corners.clear();
    const Coord_Type c1 {x1,y1};

    // TODO: check bounds for this iteration -- it shouldn't
    //       create duplicate-able rotations.
    // TODO: just iterate over map.coords for c3 and check bounds else continue.
    for (auto x3 = x1 + 1; x3<map.width; x3++) {
        for (auto y3 = y1 + 1; y3 < map.height; y3++) {
            Coord_Type c3{x3,y3};

            try {
                const auto p_c2c4 = getOtherCorners(c1, c3);
                const Coord_Type c2 = p_c2c4.first;
                const Coord_Type c4 = p_c2c4.second;

                if (c2 == c3 || c3 == c4) {continue;}

                corners.push_back({c2,c3,c4});
            }
            catch (OffGridError& e)
            {
                continue;
            }
        }
    }
}



uint16_t countRotatedSquared(const Map_Type& map)
{
    uint16_t squares = 0;
    std::vector<ThreeCoords> otherCorners {};
    for (const auto [x,y] : map.coords)
    {
        /*
         Probably easiest to test on the bottom-right corner this time.
         To generate candidate runs, we could use a coroutine
         For now, just "out" it into a container reference.

         Start with 0* rotation (and different radii?) and then keep going until 89* rotation
         */
        getPossibleCorners(map, x, y, otherCorners);
        std::println("{},{} -> {} possible squares", x,y, otherCorners.size());
        for (const auto t_c2c3c4 : otherCorners)
        {
            const auto c2 = std::get<0> (t_c2c3c4);
            const auto c3 = std::get<1> (t_c2c3c4);
            const auto c4 = std::get<2> (t_c2c3c4);

            std::println("Checking c2 {},{}: {}", c2.first, c2.second, map.coords.contains(c2));
            std::println("Checking c3 {},{}: {}", c3.first, c3.second, map.coords.contains(c3));
            std::println("Checking c4 {},{}: {}", c4.first, c4.second, map.coords.contains(c4));

            if( map.coords.contains(std::get<0>(t_c2c3c4)) &&
                map.coords.contains(std::get<1>(t_c2c3c4)) &&
                map.coords.contains(std::get<2>(t_c2c3c4))) {
                squares++;
            }
            std::println();
        }
    }
    return squares;
}

using Example_Type = std::pair<std::string, uint16_t>;

int main(void)
{
    std::filesystem::path input {"input/day03.txt"};
#if 0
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
#endif
    std::println("Part 2:");
    // Examples:...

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

    std::println(" Examples:");
    const auto egs = {
        eg14,
        // eg15,
        // eg16,
        // eg17,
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

}