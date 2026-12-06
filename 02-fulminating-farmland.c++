#include <filesystem>
#include <fstream>
#include <sstream>
#include <print>
#include <array>
#include <set>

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
        // There might be a branchless way to do this
        if (advance <= 0) {advance += 6;}

        distance += advance;
        currentColor = distance % 6;
    }

    return distance;
}

static unsigned part1(const std::string& s)
{
    std::istringstream iss {s};
    return part1(iss);
}

static unsigned part2(std::istream& input_stream)
{    
    /*
     * The optimal arrangement is to sort the commands in reverse colour order 
     * (ie. rvbgyo). For each new colour, it advances 5 (1 less than a maximum of 6).
     * Any additional letters (including the first r, since we start on r) add 6.
     * Given N commands, the optimal rearrangement achieves a distance of (6*N) - 5.
     * If a colour is missing completely, then the result is the same IF it is 
     * "skipped" (ie. instead of r -> o -> y, the sequence is r -> y). In that case
     * the advancement is less to compensate.
     * If the missing colour is at the end (eg. rvbgy), then the final colour change
     * (y->o) never happens.
     * Assigning the colours:
     *    R = 6
     *    O = 1
     *    Y = 2
     *    G = 3
     *    B = 4
     *    V = 5
     *  Then the general formula is:
     *   (6*N) - (Max - Min)
     *  With the {Max,Min} colours present in the program.
     */

    // This doesn't work nicely if I do it after the loop
    input_stream.seekg(0, std::ios_base::end);
    size_t stream_len = input_stream.tellg();
    input_stream.seekg(0, std::ios_base::beg);

    std::set<char> seen {};
    while (true)
    {
        char c;
        input_stream >> c;
        if (input_stream.eof())
        {
            break;
        }
        seen.insert(c);
    }

    Color_Type lowest = VIOLET;
    Color_Type highest = RED;
    for (char c : seen)
    {
        Color_Type col = fromChar(c);
        if (col == 0) {col = 6;}
        if (col < lowest) {lowest = col;}
        if (col > highest) {highest = col;}
    }

    return (6 * stream_len) - (highest - lowest);    
}

static unsigned part2(const std::string& s)
{
    std::istringstream iss {s};
    return part2(iss);
}


using Example_Type = std::pair<std::string, unsigned>;


int main(void) {
    const std::filesystem::path input {"input/day02.txt"};

    Example_Type eg1 {"obbvb", 16};
    Example_Type eg2 {"roygbv", 11};
    Example_Type eg3 {"vbgyor", 30};
    Example_Type eg4 {"vvvvvv", 35};
    
    std::println("Part 1");
    std::println(" Examples:");
    std::println(" {} (expected {})", part1(eg1.first), eg1.second);
    std::println(" {} (expected {})", part1(eg2.first), eg2.second);
    std::println(" {} (expected {})", part1(eg3.first), eg3.second);
    std::println(" {} (expected {})", part1(eg4.first), eg4.second);
    std::println();

    {
        std::ifstream ifstream {input};
        std::println(" Answer: {}", part1(ifstream));
        std::println();
    }

    Example_Type eg5 {"vrvbvg", 33};
    Example_Type eg6 {"groovyyoyo", 55}; // q:] ___________(o)   
    Example_Type eg7 {"roygbvroygbvroygbv", 103};

    std::println("Part 2");
    std::println(" Examples:");
    std::println(" {} (expected {})", part2(eg5.first), eg5.second);
    std::println(" {} (expected {})", part2(eg6.first), eg6.second);
    std::println(" {} (expected {})", part2(eg7.first), eg7.second);
    std::println();

    {
        // Can't figure out how to rewind the stream so it behaves properly
        std::ifstream ifstream{input};
        std::println(" Answer: {}", part2(ifstream));
    }
}