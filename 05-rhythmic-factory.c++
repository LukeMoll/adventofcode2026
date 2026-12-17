#include <print>
#include <map>
#include <set>
#include <vector>
#include <functional>
#include <numeric>
#include <string>
#include <string_view>
#include <charconv>
#include <stdexcept>
#include <fstream>
#include <filesystem>
#include <algorithm>

// strerror
#include <cstring>

using Id = unsigned;
using Op = std::function<Id(Id)>;

Id pow(Id base, unsigned power)
{
    // TOOD: check if there's a fast int power func in stdlib.
    Id result = 1;
    for (unsigned i=0; i<power; i++)
    {
        result *= base;
    }
    return result;
}

int parseInt(const std::string_view sv) {
    //  ... intended to allow the fastest possible implementation 
    //  that is useful in common high-throughput contexts
    //  - https://en.cppreference.com/cpp/utility/from_chars
    // Perfect for AoC!!
    int out = -1;
    const auto fc_result = std::from_chars(sv.data(), sv.data()+sv.length(), out);

    if (fc_result.ptr != sv.data()+sv.length())
    {
        std::println("Error parsing int: '{}'", sv);
        std::println("data={} len={}", sv.data(), sv.length());       

        int ec = static_cast<int>(fc_result.ec);
        const char * const errstr = strerror(ec);
        std::println("ptr={} ec={} ({})", fc_result.ptr, ec, errstr);
        throw std::runtime_error("Error parsing int!");
    }

    return out;
}

// Lambda builders (except bksp & oct) that accept the current value (x) and return the new value.
namespace Operations
{
    ::Op number(unsigned num)
    {
        return [num](Id x){
            return x * 10 + num;
        };
    }

    ::Op multiply(unsigned num)
    {
        return [num](Id x){
            return x * num;
        };
    }

    ::Op divide(unsigned num)
    {
        return [num](Id x){
            return x / num;
        };
    }

    ::Op replace(unsigned a, unsigned b)
    {
        // Really disgusting implementation 
        return [a,b](Id x) {
            unsigned power = 1;
            unsigned y = 0;
            do {
                auto digit = x % 10;
                x /= 10;
                if (digit == a)
                {
                    y += b * power;
                }
                else
                {
                    y += digit * power;
                }
                power *= 10;
            } while (x > 0);
            return y;
        };
    }

    const ::Op oct = [](Id x){
        unsigned power = 1;
        unsigned y = 0;
        do {
            auto unit = x % 8;
            x /= 8;
            y += unit * power;
            power *= 10;
        } while (x>0);

        return y;
    };

    const ::Op bksp = [](Id x){return x/10;};
}

// Parse the line containing operations and return vector of lambdas.
std::vector<Op> decodeOps(const std::string_view line)
{
    // Put that regex away!

    std::vector<Op> ops {};

    size_t startIdx = std::string_view::npos;
    size_t stopIdx = 0;
    while ((startIdx = line.find("[", stopIdx)) != std::string_view::npos){
        if ((stopIdx = line.find("]", startIdx)) == std::string_view::npos)
        {
            break;
        }

        const auto opSv = line.substr(startIdx+1, stopIdx-startIdx-1);

        // 1. match exact
        if (opSv == "oct")
        {
            ops.push_back(Operations::oct);
            continue;
        }

        if (opSv == "bksp")
        {
            ops.push_back(Operations::bksp);
            continue;
        }

        // 2. match [0]
        if (opSv[0] == '/')
        {
            int val = parseInt(opSv.substr(1));
            ops.push_back(Operations::divide(val));
            continue;
        }
        if (opSv[0] == '*')
        {
            int val = parseInt(opSv.substr(1));
            ops.push_back(Operations::multiply(val));
            continue;
        }

        // 3. find "->"
        size_t arrowIdx = 0;
        if ((arrowIdx = opSv.find("->")) != std::string_view::npos)
        {
            const auto valASv = opSv.substr(0, arrowIdx);
            const auto valBSv = opSv.substr(arrowIdx+2);
            // parse valA, valB into ints
            int valA = parseInt(valASv);
            int valB = parseInt(valBSv);
            ops.push_back(Operations::replace(valA, valB));
            continue;
        }

        // 4. fallback to num
        ops.push_back(Operations::number(parseInt(opSv)));
    }

    return ops;
}

// Discover all the values that can be reached after `depth` presses, starting at `x`.
void depthFirstSearch(Id x, int depth, const std::vector<Op>& ops, std::map<Id, std::vector<Id>>& allResults)
{
    if (depth <= 0) {return;}

    std::vector<Id> results2 {};
    if (allResults.contains(x))
    {
        results2 = allResults.at(x);
    }
    else
    {
        for (const auto& op : ops)
        {
            results2.push_back(op(x));
        }
        allResults.insert({x, results2});
    }

    for (const auto y : results2)
    {
        depthFirstSearch(y, depth - 1, ops, allResults);
    }
}

// Keep searching to an indefinite depth (but don't go above 4 digits!)
std::set<Id> stackSearchInfinite(Id start, const std::vector<Op>& ops)
{
    // This function is a bit over-engineered because I didn't read 
    // "at most four digits" before starting to implement
    // For example, we probably could still do it with recursion without stack overflowing

    // set is efficient to test membership
    // we could also use an [insertion-]sorted vector for log(n)
    std::set<Id> reachedNumbers {};
    // vector is efficient to use as a stack
    std::vector<Id> numbersToTry {start,};

    while(!numbersToTry.empty()) {
        const Id num = numbersToTry.back();
        numbersToTry.pop_back();
        // possible to insert the same number twice before it is tried
        // less efficient to test membership of the unsorted `numbersToTry` before insertion.
        if (reachedNumbers.contains(num))
        {
            continue;
        }
        reachedNumbers.insert(num);

        for (const auto& op: ops)
        {  
            const Id result = op(num);
            if (result <= 9999 && !reachedNumbers.contains(result))
            {
                numbersToTry.push_back(result);
            }
        }
    }
    return reachedNumbers;
}

Id sumUniqueValues(const std::vector<Op>& ops)
{
    std::map<Id,std::vector<Id>> result {};
    depthFirstSearch(0, 3, ops, result);

    std::set<Id> uniqVals {};
    for (const auto& [k,v] : result)
    {
        uniqVals.insert(v.cbegin(), v.cend());
    }
    return std::accumulate(uniqVals.cbegin(), uniqVals.cend(), 0);
}

Id sumUniqueValuesInfinite(const std::vector<Op>& ops)
{
    return std::ranges::fold_left(
        stackSearchInfinite(0, ops),
        0,
        std::plus<Id>()
    );
}

int main(void)
{
    std::filesystem::path input {"input/day05.txt"};

    std::println("Part 1:");
    const auto egOps = decodeOps("[9] [*9] [/2] [1->9] [oct] [bksp]");
    std::println(" Example: {} (expected {})", sumUniqueValues(egOps), 4268);

    std::print(" Answer: ");
    std::ifstream ifstream {input};
    std::string line{};
    std::getline(ifstream, line);
    const auto ops = decodeOps(line);
    std::println("{}", sumUniqueValues(ops));

    std::println();
    std::println("Part 2:");

    std::println(" Example: {} (expected {})", sumUniqueValuesInfinite(egOps), 35332647);
    std::print(" Answer: ");
    std::println("{}", sumUniqueValuesInfinite(ops));
}