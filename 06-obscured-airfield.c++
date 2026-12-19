#include <string>
#include <string_view>
#include <expected>
#include <map>
#include <istream>
#include <print>
#include <format>
#include <vector>
#include <set>
#include <sstream>
#include <filesystem>
#include <fstream>

using Id = unsigned;
constexpr Id INVALID {0};
using Neighbours = std::array<Id, 4>;
using AdjacencyMap = std::map<Id, Neighbours>;

// map and set are sorted containers (eg. red-black tree)
// as we use them here, we only do lookups. With a large enough
// input, unordered_{map,set} could be faster.

// Parse a string_view containing only an integer.
std::expected<Id, std::errc> parseId(const std::string_view sv)
{
    Id val = INVALID;
    const auto fc_res = std::from_chars(sv.data(), sv.data() + sv.length(), val);
    if (fc_res.ptr == sv.data() + sv.length())
    {
        return val;
    }
    else
    {
        return std::unexpected(fc_res.ec);
    }
}


constexpr unsigned CORNER = 2;
constexpr unsigned EDGE = 3;
// Count the number of nonzero neighbours (in a rectangle, between 2 and 4).
unsigned degree(const Neighbours& n)
{
    unsigned i=0;
    for (; i<n.size(); i++)
    {
        if (n[i] == INVALID)
        {
            break;
        }
    }
    return i;
}

// Adds b to the neighbours of a (not symmetric!)
// Throws if a already has 4 neighbours.
unsigned addAdjacency(AdjacencyMap& map, Id a, Id b)
{
    if (map.contains(a))
    {
        auto& neighbours = map[a];
        for (unsigned i=0; i<neighbours.size(); i++)
        {
            if (neighbours[i] == INVALID)
            {
                neighbours[i] = b;
                return i+1;
            }
        }
        throw std::runtime_error(std::format("Too many neighbours added to {}: {} and {}", a, neighbours, b));
    }
    else
    {
        map.insert({a, {b, INVALID, INVALID, INVALID}});
        return 1;
    }
}

// Returns a trivial adjacency map (with nodes numbered in order) and the center node.
// Only used for testing, since the 3x3 example isn't quite big enough.
std::pair<AdjacencyMap,Id> makeSquareMap(unsigned width)
{
    AdjacencyMap map{};
    const auto height = width;
    Id nextId = 1;

    for (unsigned y = 1; y <= height; y++)
    {
        for (unsigned x = 1; x <= width; x++)
        {
            if (x != width) {
                addAdjacency(map, nextId, nextId+1);
                addAdjacency(map, nextId+1, nextId);
            }
            if (y != height) {
                addAdjacency(map, nextId, nextId+width);
                addAdjacency(map, nextId+width, nextId);
            }
            nextId++;
        }
    }

    return {map, (width*height)/2+1};
}

AdjacencyMap buildAdjacencyMap(std::istream& istream)
{
    AdjacencyMap map{}; // Likely/guaranteed NRVO

    std::string line;
    while (std::getline(istream, line))
    {
        const std::string_view lineSv {line};
        const auto sepIdx = line.find("-");
        if (sepIdx == std::string::npos)
        {
            throw std::runtime_error(std::format("Could not parse: '{}'", line));
        }
        const auto lhsSv = lineSv.substr(0, sepIdx);

        // yolo
        Id nodeA = parseId(lhsSv).value();

        auto commaIdx = line.find(",");
        if (commaIdx == std::string::npos)
        {
            // Not found; simple a-b line
            const auto rhsSv = line.substr(sepIdx + 1);
            Id nodeB = parseId(rhsSv).value();
            addAdjacency(map, nodeA, nodeB);
            addAdjacency(map, nodeB, nodeA);
        }
        else
        {
            auto rhsIdx = sepIdx + 1;
            while(rhsIdx < lineSv.length()){
                auto rhsSv = lineSv.substr(rhsIdx, commaIdx - rhsIdx);
                auto nodeB = parseId(rhsSv).value();
                
                addAdjacency(map, nodeA, nodeB);
                addAdjacency(map, nodeB, nodeA);
                rhsIdx = commaIdx + 1;
                commaIdx = lineSv.find(",", rhsIdx);
                if (commaIdx == std::string_view::npos)
                {
                    commaIdx = lineSv.length();
                }
            }
        }
    }
    return map;
}

std::pair<std::set<Id>,std::set<Id>> findCornersAndEdges(const AdjacencyMap& map)
{
    std::set<Id> corners {};
    std::set<Id> edges {};

    for (const auto& [id, neigh] : map){
        switch (degree(neigh))
        {
            case EDGE:
                edges.insert(id);
                continue;
            case CORNER:
                corners.insert(id);
                continue;
        }
    }

    return {corners, edges};
}

std::pair<std::vector<Id>,std::vector<Id>> walkPerimeter(const AdjacencyMap& map)
{
    // Start at a corner and move to a neighbouring edge
    // Keep moving to a neighbouring, unvisited edge until we get to another corner
    // We've walked the width!
    // Now move to the other neighbouring edge and keep going until we reach a third corner
    // We've now walked the height!
    // We'll keep an ordered list of nodes so we can do the next part...

    const Id c1 = std::find_if(map.cbegin(), map.cend(), [](const auto& p){return degree(p.second) == CORNER;})->first;


    // TODO: wrap this inside a lambda (to call it twice...)
    Id previous = c1;
    Id current = map.at(c1)[0];
    std::vector<Id> width{previous, current};

    while (degree(map.at(current)) == EDGE) {
        for (const Id neigh : map.at(current))
        {
            if (neigh == previous)
            {
                continue;
            }
            if (degree(map.at(neigh)) == 4) {
                continue;
            }
            previous = current;
            current = neigh;
            width.push_back(current);
            break;
        }
    }
    const Id c2 = current;


    // We could actually skip this if we only wanted to know the dimensions --
    // divide the size of `map` by width.size().
    // However, if height is [significantly] larger than width, then it will be
    // easier later to walk along the long side first.

    // Make sure we pick the OTHER neighbour of c2 (and don't just walk back along the width)
    const auto c2n = map.at(c2);
    current = c2n[0] == previous ? c2n[1] : c2n[0];

    previous = c2;

    std::vector<Id> height{previous, current};

    while (degree(map.at(current)) == EDGE) {
        for (const Id neigh : map.at(current))
        {
            if (neigh == previous)
            {
                continue;
            }
            if (degree(map.at(neigh)) == 4) {
                continue;
            }
            previous = current;
            current = neigh;
            height.push_back(current);
            break;
        }
    }

    if (width.size() > height.size())
    {
        return {width,height};
    }
    else
    {
        return {height, width};
    }
}

std::vector<Id> walkPerpendicular(const AdjacencyMap& map, Id a, Id b, unsigned count)
{
    std::vector<Id> visitedA;
    std::vector<Id> visitedB;

    visitedA.reserve(count);
    visitedB.reserve(count);

    // starting at a and b, we want to find their neighbours c and d (respectively) such that:
    // c and d are not b and a
    // c and d have not been visited before (v)
    // d is c's neighbour and vice versa

    //     v   v
    //     |   |
    // .---a---b---.
    //     |   |
    // .---c---d---.
    //     |   |
    //     .   .

    const auto getNeighbours = [&map](const Id root){
        AdjacencyMap neigh;
        for (Id n : map.at(root))
        {
            if (n != INVALID) {
                neigh.insert({n, map.at(n)});
            }
        }
        return neigh;
    };

    while (visitedA.size() < (count))
    {
        AdjacencyMap neighA = getNeighbours(a);
        AdjacencyMap neighB = getNeighbours(b);

        neighA.erase(b);
        neighB.erase(a);
        
        if (!visitedA.empty())
        {
            neighA.erase(visitedA.back());
            neighB.erase(visitedB.back());
        }

        // neighA and neighB should have each at most 2 entries.
        // the example not being wide enough means that neighB will actually
        // have only one entry in that case.

        Id nextA = INVALID;
        Id nextB = INVALID;
        for (const auto& [c, ncs] : neighA) 
        {
            for (const Id d : ncs) {
                if (neighB.contains(d))
                {
                    nextA = c;
                    nextB = d;
                    // We don't actually need to break -- there's only one pair
                    // of nodes that satisfies this.
                    break;
                }
            }
            if (nextA != INVALID) {break;}
        }

        if (nextA == INVALID)
        {
            throw std::runtime_error(std::format("Failed to find neighbours for a={} b={}", a, b));
        }

        visitedA.push_back(a);
        visitedB.push_back(b);
        a = nextA;
        b = nextB;
    }

    visitedA.push_back(a);
    return visitedA;
}

Id findCenter(const AdjacencyMap& map)
{
    if (map.size() % 2 != 1)
    {
        throw std::runtime_error("Even count of nodes -- width and height cannot both be odd!");
        // if width (or height) were even, then any product of an even number continues to be even.
        // therefore, for the width and height to be odd, it is necessary for the count to be odd.
        // in the context of the puzzle, the exact center is undefined on an even {width,height}
    }

    const auto [width, height] = walkPerimeter(map);

    // The edge-center, in line with the true center
    const Id edgeStartA = width.at(width.size()/2);
    // Its neighbour (on either side) along the edge, to keep it walking straight.
    const Id edgeStartB = width.at(width.size()/2 - 1);

    // Take height/2 steps forward to end up in the center.
    const auto walk = walkPerpendicular(map, edgeStartA, edgeStartB, height.size()/2);

    return walk.back();
}

int main(void)
{
    std::filesystem::path input {"input/day06.txt"};

    std::pair<std::istringstream,Id> example { 
        "7-8\n"
        "6-9,8\n"
        "1-4,6\n"
        "5-7,6,2\n"
        "9-2,4\n"
        "3-1\n"
        "8-3\n", 6
    };
    
    std::println("Example: {} (Expected {})", findCenter(buildAdjacencyMap(example.first)), example.second);
    const auto squareSize = 15;

    const auto [square, squareMiddle] = makeSquareMap(squareSize);
    std::println("{}-Square: {} (Expected {})", squareSize, findCenter(square), squareMiddle);

    std::println("Part 1:");

    std::print("Answer: ");
    auto ifstream = std::ifstream(input);
    const auto map = buildAdjacencyMap(ifstream);
    const Id center = findCenter(map);
    std::println("{}", center);;
}