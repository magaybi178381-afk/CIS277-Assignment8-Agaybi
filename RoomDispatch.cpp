#include "RoomDispatch.h"
#include <cstddef>
#include <utility>

// Add private comparison and iterative sift-down helpers here.
// Choose by request count, then location, then room ID.

void buildRoomHeap(std::vector<RoomLoad>& rooms) {
    const std::size_t n = rooms.size();
    for (std::size_t i = n / 2; i-- > 0;)
        siftDown(rooms, i, n);
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap) {
    // TODO: remove and return the root, then repair the remaining heap.
    (void)heap;
    return std::nullopt;
}
