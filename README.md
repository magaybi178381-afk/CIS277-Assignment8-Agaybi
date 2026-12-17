# CIS-277 Assignment 8: Campus Help Desk Dispatch with a Max-Heap

## Student
Name: Marc Agaybi

## Design
Open-request counts live in a max-heap stored in a `std::vector<RoomLoad>`. Whole records are swapped so name, ID and count stay together. Priority: more requests, then earlier case-sensitive location, then smaller room ID.

- `buildRoomHeap`: iterative sift-down from the last parent back to the root, in place, O(n).
- `takeBusiest`: returns `std::nullopt` if empty. Otherwise it saves the root, moves the last record to the root, calls `pop_back`, and sifts down, O(log n).

**Trace** (counts `[2, 5, 3, 9, 7, 6, 4]`):
- Build: `[2,5,6,9,7,3,4]` then `[2,9,6,5,7,3,4]` then `[9,2,6,5,7,3,4]` then `[9,7,6,5,2,3,4]`
```
            9 (Library 10)
        /               \
   7 (Cafeteria 11)    6 (Media Center 52)
    /        \            /         \
5 (Library 31) 2 (Comp Lab 24) 3 (Tutoring 17) 4 (Advising 40)
```
- Take: remove 9, promote 4 (Advising 40): `[4,7,6,5,2,3]`, swap with 7: `[7,4,6,5,2,3]`, swap with 5: `[7,5,6,4,2,3]`

## How to Compile
    g++ -std=c++23 main.cpp RoomDispatch.cpp -o dispatch
    g++ -std=c++23 -I. tests/tie_test.cpp RoomDispatch.cpp -o tie

## How to Run
    ./dispatch
    python validate.py
    ./tie

## Tests and Results
- Demo output: `10 | Library | 9`, `11 | Cafeteria | 7`, `52 | Media Center | 6`.
- Validator: **9/9 checks passed**.
- My test (`tests/tie_test.cpp`): five rooms tied at 4 requests. Expected order, stated before running: Advising 5, Advising 12, Library 3, Library 20, library 1. Result: PASS.

## Analysis Questions
- **New root after the first take?** Cafeteria, room 11, 7 requests.
- **What happened to the removed record?** It was copied out as the return value, its slot was overwritten by the last record, and `pop_back` shrank the vector, so it is no longer in the vector.
- **Why is serving three rooms cheaper than a full sort?** Building is O(n) and three takes cost O(log n) each, versus O(n log n) to sort everything.

## AI Use
- **Adapted code:** the sift-down idea comes from the course lesson "Heap Sort with Seven Numbers", rewritten iteratively. Starter files are unchanged.
- **AI assistance:** Claude (Anthropic) drafted `RoomDispatch.cpp`, `tests/tie_test.cpp` and this README. I reviewed the code and ran all tests.
