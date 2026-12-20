#include "RoomDispatch.h"
#include <iostream>

int main() {
    std::vector<RoomLoad> rooms{
        {{31, "Library"}, 5}, {{0, ""}, 0}, {{10, "Library"}, 5},
        {{52, "Media Center"}, 6}, {{24, "Computer Lab"}, 5}
    };

    // Prediction before running: 52, 24, 10, 31, 0.
    // At five requests, location breaks the first tie and ID breaks the next.
    const std::vector<RoomLoad> expected{
        {{52, "Media Center"}, 6}, {{24, "Computer Lab"}, 5},
        {{10, "Library"}, 5}, {{31, "Library"}, 5}, {{0, ""}, 0}
    };
    buildRoomHeap(rooms);
    for (const auto& want : expected) {
        const auto got = takeBusiest(rooms);
        if (!got || got->room.id != want.room.id ||
            got->room.location != want.room.location ||
            got->openRequests != want.openRequests) {
            std::cerr << "FAIL: expected room " << want.room.id << '\n';
            return 1;
        }
        std::cout << got->room.id << ' ';
    }
    if (!rooms.empty() || takeBusiest(rooms)) {
        std::cerr << "FAIL: expected an empty heap\n";
        return 1;
    }
    std::cout << "\nPASS: dispatch order and complete records\n";
}
