#include <print>
#include <fstream>
#include <unordered_map>

using Id_Type = unsigned;
using Count_Type = unsigned;

int main(void)
{
    // TODO: construct std::filesystem::path first and assert it exists
    auto ifstream = std::ifstream("input/day01.txt");

    auto counts = std::unordered_map<Id_Type, Count_Type>();

    // Stream file -> convert to int -> add to map
    while (true)
    {
        Id_Type id {0};
        ifstream >> id; // Read one number from the stream
        if (ifstream.eof()) {
            // This only gets set after an attempted operation.
            break;
        }

        if (counts.contains(id))
        {
            counts[id]++;
        }
        else {
            counts.insert({id, 1});
        }
    }

    // These initialisers could fail if the first ID is the 1st/2nd most/least popular
    auto top1 = counts.begin();
    auto top2 = counts.begin();
    auto top3 = counts.begin();

    auto bottom1 = counts.begin();
    auto bottom2 = counts.begin();
    auto bottom3 = counts.begin();

    for (auto it=counts.begin(); it != counts.end(); it++)
    {
        const auto [id, count] = *it;

        if (count > top1->second) {
            top3 = top2;
            top2 = top1;
            top1 = it;
        }
        else if (count > top2->second)
        {
            top3 = top2;
            top2 = it;
        }
        else if (count > top3->second)
        {
            top3 = it;
        }
        
        if (count < bottom1->second) {
            bottom3 = bottom2;
            bottom2 = bottom1;
            bottom1 = it;
        }
        else if (count < bottom2->second) {
            bottom3 = bottom2;
            bottom2 = it;
        }
        if (count < bottom3->second) {
            bottom3 = it;
        }
    }

    if (top1 == top2 || top2 == top3) {
        std::println("Assertion error");
        std::println("top1: {}={}", top1->first, top1->second);
        std::println("top2: {}={}", top2->first, top2->second);
        std::println("top3: {}={}", top3->first, top3->second);
        std::exit(1);
    }

    if (bottom1 == bottom2 || bottom2 == bottom3) {
        std::println("Assertion error");
        std::println("bottom1: {}={}", bottom1->first, bottom1->second);
        std::println("bottom2: {}={}", bottom2->first, bottom2->second);
        std::println("bottom3: {}={}", bottom3->first, bottom3->second);
        std::exit(1);
    }

    std::println("Part 1: {}*{}*{} = {}", top1->first, top2->first, top3->first, (top1->first*top2->first*top3->first));
    std::println("Part 2: {}*{}*{} = {}", bottom1->first, bottom2->first, bottom3->first, (bottom1->first*bottom2->first*bottom3->first));
}