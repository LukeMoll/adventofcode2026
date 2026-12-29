#include <string>
#include <string_view>
#include <vector>
#include <print>
#include <filesystem>
#include <fstream>
#include <cmath>
#include <limits>

// ""sv
using namespace std::literals;

using Example_Type = std::pair<std::string, std::string>;

// 1e14, but that's a double.
constexpr size_t PasswordStartOffset = 100000000000000;

const std::string_view toStringView(const std::vector<char>& vec)
{
    return {vec.data(), vec.size()};
}

size_t calculateIteration(size_t seedLength, size_t pos)
{
    // Can we represent 1e14 exactly in a ssize_t (i64) and a double (53 bit mantissa)?
    static_assert(std::numeric_limits<ssize_t>::max() > PasswordStartOffset);
    static_assert((1L << std::numeric_limits<double>::digits) > PasswordStartOffset);

    if (pos < seedLength) {return 0;}

    // Solve 
    // ½x² + ½x + (seedLength - pos) > 0

    const double a = 0.5;
    const double b = 0.5;
    const double c = static_cast<ssize_t>(seedLength) - static_cast<ssize_t>(pos);
    // c is large and negative
    // b² is close to zero
    // 4ac is large and negative
    // b² - 4ac is large and positive
    
    // Answer including the positive sqrt of x.
    const auto xPos = (-b + std::sqrt(b*b - (4*a*c)))/(2*a);

    return std::ceil(xPos);
}

std::string applyAlgorithm(const std::string& seed, size_t start, size_t len)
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

    // The arithmetic series/quadratic is instructive; we only care about the section [start:start+len].
    // Therefore we can reduce the search to an earlier iteration. We may be able to do this significantly...

    const auto minLength = start + len;
    const auto predictedIteration = calculateIteration(seed.length(), minLength);
    const auto requiredLength = seed.length() + (predictedIteration * (predictedIteration + 1) / 2);
    std::vector<char> buf(seed.begin(), seed.end());
    buf.reserve(requiredLength);      

    size_t i=0;
    while (buf.size() < minLength)
    {
        // Select i+1 characters, starting from index i, in reverse order.
        auto rend = buf.rend() - i;
        auto rbeg = rend - (i+1);
        if (buf.size() + std::distance(rbeg, rend) > buf.capacity())
        {
            throw std::runtime_error(std::format(
                "Can't insert {} elements into vector containing {} (out of a total capacity of {})",
                std::distance(rbeg, rend), buf.size(), buf.capacity()
            ));
            // buf.push_back would usually invalidate iterators rend, rbeg, rit
            // however, since we've reserved the vector ahead of time, the capacity does not change
            // and therefore push_back does not invalidate the iterators!   
        }
        for (auto rit = rbeg; rit != rend; rit++)
        {            
            buf.push_back(*rit);
        }
        i++;
    }

    auto it = buf.begin() + (start - 1);
    return std::string(it, it + len);
}

auto applyAlgorithm(std::tuple<std::string, size_t, size_t> tup)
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

    size_t passwordStart = 0;
    std::getline(istream, line);
    std::string_view sv(line);
    sv = sv.substr("Password start: "sv.length());
    std::from_chars(sv.data(), sv.data() + sv.length(), passwordStart);
    

    size_t passwordLength = 0;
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

size_t reduceOffset(const size_t seedLen, const size_t pos)
{
    // Given a character position `pos`, return an earlier position that
    // contains the same character. Should reduce by roughly the square root?
    if (pos < seedLen) {return pos;}

    const auto iter = calculateIteration(seedLen, pos);
    
    auto lenAfterIter = seedLen + ((iter) * (iter + 1))/2;
    auto lenBeforeIter = seedLen + ((iter - 1) * (iter))/2;

    if (lenBeforeIter > pos || lenAfterIter < pos)
    {
        throw std::runtime_error(std::format("Failed sanity check!"));
    }

    auto res = (iter-1) + (lenAfterIter - pos);

    return res;
}

auto reduceAndApply(const std::string& seed, size_t passwordStart, size_t passwordLen)
{
    // Equivalent to applyAlgorithm, but more efficient for larger inputs.

    // This is a balancing act between how long we want to spend on applyAlgorithm,
    // and how many iterations of reduceOffset we want to call.
    constexpr size_t calculateLen = 1'000'000;
    const auto seedLen = seed.length();

    const std::string str = applyAlgorithm(seed, 0, calculateLen);

    std::vector<char> chars;
    chars.reserve(passwordLen);
    for (size_t i=0; i<passwordLen; i++)
    {
        size_t offset = passwordStart + i;
        while (offset >= calculateLen)
        {
            auto newOffset = reduceOffset(seedLen, offset);
            if (newOffset >= offset)
            {
                throw std::runtime_error(std::format("reduceOffset({}, {}) -> {}! what gives?", seedLen, offset, newOffset));
            }
            offset = newOffset;
        }
        chars.push_back(str.at((offset)));
    }

    return std::string(chars.begin(), chars.end());    
}

auto reduceAndApply(std::tuple<std::string, size_t, size_t> tup)
{
    return reduceAndApply(
        std::get<0>(tup),
        std::get<1>(tup),
        std::get<2>(tup)
    );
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
    auto egParams = parseInput(egIss);
    std::println("Example: {} (expected {})", applyAlgorithm(egParams), eg.second);
    
    std::print("Part 1: ");
    std::ifstream ifstream(input);
    auto params = parseInput(ifstream);
    std::println("{}", applyAlgorithm(params));
    std::println("{}{} (using Part 2 method)", std::string("Part 1: "sv.length(), ' '), reduceAndApply(params));

    std::println(" ---");
    std::get<1>(egParams) += PasswordStartOffset;
    std::println("Example: {} (expected {})", reduceAndApply(egParams), "edebcaac"sv);


    std::print("Part 2: ");
    std::get<1>(params) += PasswordStartOffset;
    std::println("{}", reduceAndApply(params));
}