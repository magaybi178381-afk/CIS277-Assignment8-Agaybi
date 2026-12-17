#include "RoomDispatch.h"
#include <iostream>

int main() {
    std::vector<RoomLoad> rooms{
        {{20, "Library"}, 4}, {{1, "library"}, 4}, {{12, "Advising"}, 4},
        {{3, "Library"}, 4},  {{5, "Advising"}, 4}};
    const unsigned expectedIds[] = {5, 12, 3, 20, 1};
    buildRoomHeap(rooms);
    for (unsigned id : expectedIds) {
        auto next = takeBusiest(rooms);
        if (!next || next->room.id != id) {
            std::cerr << "FAIL: expected room " << id << '\n';
            return 1;
        }
    }
    if (takeBusiest(rooms).has_value()) { std::cerr << "FAIL: expected empty\n"; return 1; }
    std::cout << "PASS tied counts dispatch order\n";
}
