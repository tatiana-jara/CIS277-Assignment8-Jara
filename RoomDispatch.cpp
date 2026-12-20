#include "RoomDispatch.h"
#include <cstddef>
#include <utility>

namespace {
bool higherPriority(const RoomLoad& a, const RoomLoad& b) {
    if (a.openRequests != b.openRequests) {
        return a.openRequests > b.openRequests;
    }
    if (a.room.location != b.room.location) {
        return a.room.location < b.room.location;
    }
    return a.room.id < b.room.id;
}

// Adapted from the CIS 277 lesson "Heap Sort with Seven Numbers".
void siftDown(std::vector<RoomLoad>& heap, std::size_t root) {
    while (root < heap.size() / 2) {
        std::size_t child = 2 * root + 1;
        const std::size_t right = child + 1;
        if (right < heap.size() && higherPriority(heap[right], heap[child])) {
            child = right;
        }
        if (!higherPriority(heap[child], heap[root])) {
            break;
        }
        std::swap(heap[root], heap[child]);
        root = child;
