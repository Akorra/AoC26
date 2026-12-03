#include "aoc/aoc.hpp"

namespace {

using namespace aoc;

auto part1(std::string_view input) -> i64 {
    std::array<uint32_t,1000> counts{};

    uint32_t v=0;
    for(char c : input)
    {
        if(c != '\n')
            v = v*10 + static_cast<uint32_t>(c-'0');
        else
        {
            ++counts[v];
            v=0;
        }
    }

    if(v!=0) counts[v]++;

    struct freq { uint32_t count=0; uint32_t id=0; };
    freq top3[3]{};

    for(uint32_t i=0; i<1000; ++i)
    {
        uint8_t j=0;
        while(j<3 && counts[i] > top3[j].count) j++;

        for(uint8_t l=0; l+1<j; l++)
            top3[l] = top3[l+1];

        if(j>0) 
            top3[j-1] = {counts[i], i};
    }

    return static_cast<i64>(top3[0].id)*top3[1].id*top3[2].id;
}

auto part2(std::string_view input) -> i64 {
    std::array<uint32_t,1000> counts{};

    uint32_t v=0;
    for(char c : input)
    {
        if(c != '\n')
            v = v*10 + static_cast<uint32_t>(c-'0');
        else
        {
            ++counts[v];
            v=0;
        }
    }

    if(v!=0) counts[v]++;

    struct freq { uint32_t count=std::numeric_limits<uint32_t>::max(); uint32_t id=0; };
    freq top3[3]{};

    for(uint32_t i=0; i<1000; ++i)
    {
        uint8_t j=0;
        while(j<3 && counts[i] > 0 && counts[i] < top3[j].count) j++;

        for(uint8_t l=0; l+1<j; l++)
            top3[l] = top3[l+1];

        if(j>0) 
            top3[j-1] = {counts[i], i};
    }

    return static_cast<i64>(top3[0].id)*top3[1].id*top3[2].id;
}

}  // namespace

auto main(int argc, char** argv) -> int { return aoc::run(argc, argv, 1, part1, part2); }
