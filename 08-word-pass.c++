#include <string>
#include <string_view>
#include <vector>
#include <print>
#include <filesystem>
#include <fstream>

using namespace std::literals;

using Example_Type = std::pair<std::string, std::string>;

std::string toString(const std::vector<char>& vec)
{
    std::string res(vec.size(), ' ');

    for (size_t i=0; i<vec.size(); i++)
    {
        res.at(i) = vec.at(i);
    }

    return res;
}

const std::string_view toStringView(const std::vector<char>& vec)
{
    return {vec.data(), vec.size()};
}

std::string applyAlgorithm(const std::string& seed, unsigned start, unsigned len)
{
    // The algorithm increases the length of the string following the arithmetic series
    //   n     n(n+1)
    //   Σx =  ______
    //  x=1      2

    // = (0.5 x**2) + (0.5 x)

    // Combined with the constants seed.length(), start, and len, this forms a quadratic
    // for which we can find the positive root, which will tell us the number of iterations
    // required to get the answer

    // However, since we haven't worked out a way to _perform_ the algorithm without iterating,
    // we might as well loop until the length exceeds the length required.

    const auto minLength = start + len;

    // fa     765irly efficient growing
    std::vector<char> buf(seed.begin(), seed.end());
    // to avoid the final copy, we could use the calculation from the above comment.
    buf.reserve(minLength); 

    unsigned i=0;
    while (buf.size() < minLength)
    {
        // Select i+1 characters, starting from index i, in reverse order.
        auto rend = buf.rend() - i;
        auto rbeg = rend - (i+1);
        for (auto rit = rbeg; rit != rend; rit++)
            {buf.push_back(*rit);}
        i++;
    }

    auto it = buf.begin() + (start - 1);
    return std::string(it, it + len);
}

auto applyAlgorithm(std::tuple<std::string, unsigned, unsigned> tup)
{
    return applyAlgorithm(
        std::get<0>(tup),
        std::get<1>(tup),
        std::get<2>(tup)
    );
}

auto parseInput(std::istream& istream)
{
    std::string line {};

    std::getline(istream, line);
    std::string seed = line.substr("Seed: "sv.length());

    unsigned passwordStart = 0;
    std::getline(istream, line);
    std::string_view sv(line);
    sv = sv.substr("Password start: "sv.length());
    std::from_chars(sv.data(), sv.data() + sv.length(), passwordStart);
    

    unsigned passwordLength = 0;
    std::getline(istream, line);
    sv = line;
    sv = sv.substr("Password length: "sv.length());
    std::from_chars(sv.data(), sv.data() + sv.length(), passwordLength);

    if (line.length() == 0 || passwordStart == 0 || passwordLength == 0)
    {
        throw std::runtime_error("Failed to parse!");
    }

    return std::make_tuple(seed, passwordStart, passwordLength);
}

int main(void) {
    std::filesystem::path input {"input/day08.txt"};

    Example_Type eg = {
        "Seed: abcde\n"
        "Password start: 60\n"
        "Password length: 8\n",
        "dceacbed"
    };

    std::istringstream egIss(eg.first);
    std::println("Example: {} (expected {})", applyAlgorithm(parseInput(egIss)), eg.second);

    std::print("Part 1: ");
    std::ifstream ifstream(input);
    std::println("{}", applyAlgorithm(parseInput(ifstream)));
}