#include "aoc/aoc.hpp"

namespace {

using namespace aoc;

static constexpr i32 waypoints(char c) noexcept {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        default:  return 5; // Assume 'v'
    }
}

auto part1(std::string_view input) -> i64 {
    i64 score=0;
    i32 curr=0, next=0;
    for(char c : input) 
    {
        if(c == '\n') break;
        next = waypoints(c);
        score += ((next-curr-1)%6 + 6)%6+1;
        curr = next;
    }
    return score;
}

auto part2(std::string_view input) -> i64 {
    std::array<i64, 6> counts{};
    for(char c : input) 
    {   
        if(c == '\n') break;
        counts[waypoints(c)]++;
    }

    i64 score=0;
    i32 curr=0, next=0;
    do
    {   
        if(counts[next] > 0) 
        {
            score += (counts[next]-1)*6 + ((next-curr-1)%6 + 6)%6+1;
            curr = next;
        }
        next = (next+5)%6;
    }while(next != 0);
    return score;
}

}  // namespace

auto main(int argc, char** argv) -> int { return aoc::run(argc, argv, 2, part1, part2); }
