#include "RoomDispatch.h"
#include <cstddef>
#include <utility>

namespace {

bool comesFirst(const RoomLoad& a, const RoomLoad& b) {
    if (a.openRequests != b.openRequests) return a.openRequests > b.openRequests;
    if (a.room.location != b.room.location) return a.room.location < b.room.location;
    return a.room.id < b.room.id;
}

void siftDown(std::vector<RoomLoad>& heap, std::size_t parent, std::size_t size) {
    while (true) {
        std::size_t child = 2 * parent + 1;
        if (child >= size) return;
        if (child + 1 < size && comesFirst(heap[child + 1], heap[child]))
            ++child;
        if (!comesFirst(heap[child], heap[parent])) return;
        std::swap(heap[parent], heap[child]);
        parent = child;
    }
}

}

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
