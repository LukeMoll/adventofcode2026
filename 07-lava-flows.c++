#include <string>
#include <variant>
#include <istream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <print>
#include <filesystem>
#include <fstream>

// This might be a good Day to use xtensor...
using Coord = std::pair<int, int>;

Coord operator+(const Coord a, const Coord b)
{
    return {a.first + b.first, a.second + b.second};
}

// A location (eg. A, XYZ, SHOVEL)
using Loc = std::string;

using Offset = std::pair<Loc, Coord>;
using Between = std::pair<Loc,Loc>;

// Possible "Value" to a "Key" Loc,
using Descr = std::variant<Coord, Offset, Between>;

using Instructions = std::unordered_map<Loc, Descr>;

// Parse a coordinate or offset
Coord parseCoord(const std::string_view sv)
{
    const auto sep = sv.find(",");
    const auto firstSv = sv.substr(0, sep);
    const auto secondSv = sv.substr(sep +1);

    const auto parseWithPlus = [](std::string_view sv){
        if (sv[0] == '+')
        {
            // from_chars won't do a +...
            sv = sv.substr(1);
        }
        int val = 0;
        std::from_chars(sv.data(), sv.data()+sv.length(), val);
        // TODO: check return value of from_chars
        return val;
    };
    
    return {parseWithPlus(firstSv), parseWithPlus(secondSv)};
}

Coord getMidpoint(const Coord& a, const Coord& b)
{
    auto c = a + b;
    if (c.first % 2 != 0 || c.second % 2 != 0)
    {
        throw std::runtime_error(std::format("Could not find exact midpoint of {} and {}", a, b));
    }
    return {c.first / 2, c.second / 2};
}

std::pair<Loc,Descr> parseLine(const std::string_view sv)
{
    // We can replace this with ' '
    const auto spaceIdx = sv.find(" is ");
    std::string loc (sv.substr(0, spaceIdx));

    if (sv[spaceIdx + 4] == 'a')
    {
        // At (literal)!
        return {loc, parseCoord(sv.substr(spaceIdx + 7))};
    }
    else if(sv[spaceIdx + 4] == 'b')
    {
        // Between/and
        const auto locAStart = spaceIdx + 4 + 8;
        // Likewise, we could match on the first space.
        const auto locAEnd = sv.find(" and ", locAStart);
        const auto locBStart = locAEnd + 5;
        
        const std::string locA (sv.substr(locAStart, locAEnd - locAStart));
        const std::string locB (sv.substr(locBStart));
        return {loc, Between(locA, locB)};
    }
    else
    {
        const auto offsetStart = spaceIdx + 4;
        const auto offsetEnd = sv.find(" from ", offsetStart);
        const auto offsetSv = sv.substr(offsetStart, offsetEnd - offsetStart);
        const auto offset = parseCoord(offsetSv);

        const auto locStart = offsetEnd + 6;
        const std::string offLoc(sv.substr(locStart));
        return {loc, Offset(offLoc, offset)};
    }
}

Instructions parseInstructions(std::istream& is)
{
    Instructions result {};

    // Optimisation
    std::unordered_map<Loc, Coord> literals;

    std::string line;
    while (std::getline(is, line))
    {
        auto [loc,d] = parseLine(line);

        // Optimisation: if we can resolve an offset immediately (since we've 
        // already seen the location it references, and that reference is a 
        // literal), we do so before inserting it.
        if (std::holds_alternative<Offset>(d))
        {
            const auto off = std::get<Offset>(d);
            if (literals.contains(off.first))
            {
                d = off.second + literals.at(off.first);
                literals.insert({loc,std::get<Coord>(d)});
                std::println("Eagerly resolving Offset '{}' ({} from '{}')", loc, off.second, off.first);
            }
        }
        else if (std::holds_alternative<Coord>(d))
        {   
            literals.insert({loc,std::get<Coord>(d)});
        }

        result.insert({loc,d});
    }

    return result;
}

Coord resolve(Instructions& instr, Loc target)
{
    std::vector<Loc> stack {target};

    while (!stack.empty())
    {
        auto& loc = stack.back();
        auto& descr = instr.at(loc);
        if (std::holds_alternative<Offset>(descr))
        {
            const auto& opLoc = std::get<Offset>(descr).first;
            const auto& opDesc = instr.at(opLoc);
            if (std::holds_alternative<Coord>(opDesc))
            {
                // We can resolve the offset right now!
                instr.at(loc) = std::get<Coord>(opDesc) + std::get<Offset>(descr).second;
                stack.pop_back();
            }
            else
            {
                stack.push_back(opLoc);
            }
        }
        else if (std::holds_alternative<Between>(descr))
        {
            // if the operands are both Coord, then resolve it now and push back!
            // else, push the operand(s)
            const auto& between = std::get<Between>(descr);
            if (std::holds_alternative<Coord>(instr.at(between.first)) && 
                std::holds_alternative<Coord>(instr.at(between.second)))
            {
                instr.at(loc) = getMidpoint(
                    std::get<Coord>(instr.at(between.first)),
                    std::get<Coord>(instr.at(between.second))
                );
                stack.pop_back();
            }
            else
            {
                // One of these may already be a Coord, but this way simplifies the logic!
                stack.push_back(between.first);
                stack.push_back(between.second);
            }
        }
        else
        {
            stack.pop_back();
        }
    }

    // If we've updated everything, `target` should be in `instr` as a `Coord`.
    // Otherwise, we'll throw bad_get!
    return std::get<Coord>(instr.at(target));
}

// Despite the elves' warning, we'll _parse_ the entire input, but _calculate_ it lazily.
// We can modify the map in-place when we know the outcomes of certain results.
// We'll make a stack of required Locs, until we reach a Coord.
// Then back-track, updating as we go.
// This would be a lovely visualisation!

void printInstructions(const Instructions& instrs)
{
    for (const auto& [loc, desc] : instrs)
    {
        std::print("'{}': ", loc);

        // We should learn how to use std::visit etc.
        if (std::holds_alternative<Offset>(desc))
        {
            std::println("Offset {}", std::get<Offset>(desc));
        }
        else if (std::holds_alternative<Coord>(desc))
        {   
            std::println("Coord {}", std::get<Coord>(desc));
        }
        else {
            std::println("Between {}", std::get<Between>(desc));
        }
    }
}

int main(void)
{
    std::filesystem::path input {"input/day07.txt"};

    std::pair<std::string, Coord> example = {
        "A is at 10606,13707\n"
        "B is +17,-161 from A\n"
        "C is -91,+60 from D\n"
        "E is at 10379,13888\n"
        "G is +0,-0 from H\n"
        "SHOVEL is between F and C\n"
        "F is at 9960,13817\n"
        "D is between E and B\n", {10185,13797}};

    std::istringstream egIss(example.first);

    auto egInstrs = parseInstructions(egIss);
    const auto egResult = resolve(egInstrs, "SHOVEL");
    std::println("Example: {} (expected {})", egResult, example.second);

    std::ifstream ifstream (input);
    auto instrs = parseInstructions(ifstream);
    std::print("Part 1: SHOVEL=");
    const auto resShovel = resolve(instrs, "SHOVEL");
    // this exact format to be accepted by AoC :[
    std::println("{},{}", resShovel.first, resShovel.second);

    // TODO: ARGHGHGHGHGHGHGHGHGH
    std::print("Part 2: X=");
    const auto resX = resolve(instrs, "X");
    std::println("{},{}", resX.first, resX.second);
    
}