#include <print>
#include <map>
#include <set>
#include <vector>
#include <functional>
#include <numeric>

using Op = std::function<int(int)>;
using Id = unsigned;

int pow(int base, unsigned power)
{
    int result = 1;
    for (unsigned i=0; i<power; i++)
    {
        result *= base;
    }
    return result;
}

namespace Operations
{
    ::Op number(int num)
    {
        return [num](int x){
            return x * 10 + num;
        };
    }

    ::Op multiply(int num)
    {
        return [num](int x){
            return x * num;
        };
    }

    ::Op divide(int num)
    {
        return [num](int x){
            return x / num;
        };
    }

    ::Op replace(int a, int b)
    {
        // Really disgusting implementation 
        return [a,b](int x) {
            int power = 1;
            int y = 0;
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

    const ::Op oct = [](int x){
        int power = 1;
        int y = 0;
        do {
            auto unit = x % 8;
            x /= 8;
            y += unit * power;
            power *= 10;
        } while (x>0);

        return y;
    };

    const ::Op bksp = [](int x){return x/10;};
}

std::vector<Op> decodeOps(const std::string& foo)
{
    // TODO: figure out how to do stuff in C++
    // [9] [*9] [/2] [1->9] [oct] [bksp]
    return {
        Operations::number(9),
        Operations::multiply(9),
        Operations::divide(2),
        Operations::replace(1,9),
        Operations::oct,
        Operations::bksp
    };
}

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
        for (const auto op : ops)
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

int main(void)
{
    const auto ops = decodeOps("");
    std::map<Id,std::vector<Id>> result {};
    depthFirstSearch(0, 3, ops, result);

    std::set<Id> uniqueValues {};
    for (const auto& [k,v] : result)
    {
        uniqueValues.insert(v.cbegin(), v.cend());
    }
    std::println("Total: {}", std::accumulate(uniqueValues.cbegin(), uniqueValues.cend(), 0));
}