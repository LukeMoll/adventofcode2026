#include <print>
#include <fstream>
#include <unordered_map>
#include <list>

using Id_Type = unsigned;
using Count_Type = unsigned;

int main(void)
{
    // TODO: construct std::filesystem::path first and assert it exists
    std::ifstream ifstream {"input/day01.txt"};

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

    std::list<std::unordered_map<Id_Type, Count_Type>::const_iterator> lTop3, lBottom3;

    size_t nTop = 0;
    size_t nBottom = 0;
    for (auto countsIt=counts.begin(); countsIt != counts.end(); countsIt++)
    {
        const auto [id, count] = *countsIt;

        bool topFound = false;
        for (auto topIt = lTop3.begin(); topIt != lTop3.end(); topIt++)
        {
            // we should abandon this loop after 3 iterations.
            if (count > (*topIt)->second)
            {
                lTop3.insert(topIt, countsIt);
                topFound = true;
                nTop++;
                break;
            }
        }
        if (!topFound && nTop < 3)
        {
            lTop3.insert(lTop3.end(), countsIt);
            nTop++;
        }

        bool bottomFound = false;
        for (auto bottomIt = lBottom3.begin(); bottomIt != lBottom3.end(); bottomIt++)
        {
            // Identical to the upper section, but using <.
            if (count < (*bottomIt)->second)
            {
                lBottom3.insert(bottomIt, countsIt);
                bottomFound = true;
                nBottom++;
                break;
            }
        }
        if (!bottomFound && nBottom < 3)
        {
            lBottom3.insert(lBottom3.end(), countsIt);
            nBottom++;
        }
    }

    if (lTop3.size() < 3 || lTop3.size() < 3)
    {
        std::println("Assertion error!");
        std::exit(1);
    }

    auto it = lTop3.begin();
    const auto top1 = *(it++);
    const auto top2 = *(it++);
    const auto top3 = *(it);

    it = lBottom3.begin();
    const auto bottom1 = *(it++);
    const auto bottom2 = *(it++);
    const auto bottom3 = *(it);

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