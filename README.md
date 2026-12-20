# CIS277-Assignment8-Jara

## Student

Tatiana Jara

## Design

## Design

I plan to use a max-heap to identify the three rooms with the highest number of open support requests.

I will create two helper functions. The first one, `higherPriority`, will compare rooms based on the number of open requests. If two rooms have the same number of requests, I will compare their location names in ascending, case-sensitive order. If both locations are the same, I will compare their numeric room IDs in ascending order.

The second helper function, `siftDown`, will compare a parent with its higher-priority child and swap them when necessary. This process will continue until the heap property is restored or a leaf is reached.

In `buildRoomHeap`, I will start from the last parent and work backward to the root. Since leaves have no children, they already satisfy the heap property.

In `takeBusiest`, I will save the root, move the last record to the root position, and remove the last element from the vector. Then, I will call `siftDown` to restore the heap property. If the heap is empty, the function will return `std::nullopt`.

I will keep each room ID, location, and request count together during every operation. After three dispatches, the remaining four rooms will stay in a valid max-heap.

## Built max-heap

Each node shows the request count, location and room ID. The counts in level order are `[9, 7, 6, 5, 2, 3, 4]`.

```mermaid
flowchart TD
    A["9 · Library 10"] --> B["7 · Cafeteria 11"]
    A --> C["6 · Media Center 52"]
    B --> D["5 · Library 31"]
    B --> E["2 · Computer Lab 24"]
    C --> F["3 · Tutoring 17"]
    C --> G["4 · Advising 40"]
```

## First dispatch

| Step | Active request counts |
| --- | --- |
| Save Library 10, promote Advising 40 and remove the last slot | `[4, 7, 6, 5, 2, 3]` |
| Swap 4 with 7 because 7 outranks 6 | `[7, 4, 6, 5, 2, 3]` |
| Swap 4 with 5 because 5 outranks 2 | `[7, 5, 6, 4, 2, 3]` |

The new root is Cafeteria 11 with 7 open requests. `takeBusiest` saves Library 10 for return before replacing the root. After the last record moves to the root, `pop_back()` removes its old slot. The vector now contains only the six rooms still waiting.

After three dispatches, the remaining heap is `[5, 4, 3, 2]`. Library 31 is next.

## Cost

Building the heap takes O(n) record comparisons. Each removal takes O(log n) comparisons in the worst case. Both operations use O(1) extra records. Serving three rooms can take fewer operations than sorting the whole directory because the algorithm stops after three removals and leaves the other rooms in heap order.

## How to Compile and Run

A C++23-capable GCC compiler and Python 3 are required.
Run the following commands from the repository root using Windows PowerShell.

### Campus Help Desk Dispatch

#### How to Compile

```powershell
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDispatch.cpp -o dispatch.exe
```

#### How to Run

```powershell
.\dispatch.exe
```

### Student Tests

#### How to Compile

```powershell
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDispatch.cpp -o student_tests.exe
```

#### How to Run

```powershell
.\student_tests.exe
```

### Public Validator

```powershell
python validate.py
```

## Tests and Results

### Campus Help Desk Dispatch

The program successfully dispatched the three rooms with the highest number of open requests.

```text
10 | Library | 9
11 | Cafeteria | 7
52 | Media Center | 6
```

### Student Test

I tested rooms with the same number of open requests to verify that the priority rules were applied correctly.

#### Predicted Order

| Room ID | Location | Open Requests |
| --- | --- | --- |
| 52 | Media Center | 6 |
| 24 | Computer Lab | 5 |
| 10 | Library | 5 |
| 31 | Library | 5 |
| 0 | Empty string | 0 |

Predicted ID order: 52, 24, 10, 31, 0.

Computer Lab comes before Library because of alphabetical order.
Library 10 comes before Library 31 because it has a smaller numeric room ID.

#### Actual Result

```text
52 24 10 31 0
PASS: dispatch order and complete records
```

The actual result matched the predicted order. The test also confirmed that each room record remained complete and that an empty heap returned `std::nullopt`.

### Public Validator Results

The public validator was executed successfully through GitHub Actions.

```text
PASS empty
PASS one room, zero requests
PASS two rooms
PASS lecture example, stop after three
PASS lecture example, drain the heap
PASS ties by location and numeric ID
PASS left child only during repair
PASS already heap ordered, build only
PASS unsigned boundary values

9/9 checks passed
```

Both the public validator and student checks passed successfully in GitHub Actions.

## AI Use

I adapted the sift-down approach from the course lesson "Heap Sort with Seven Numbers" to work with RoomLoad records.

I used ChatGPT to help me understand how a max-heap works, and create a student test with tied request counts. ChatGPT also helped me create a GitHub Actions workflow to run the demonstration and my student tests.

I verified the program output through GitHub Actions, compared the actual dispatch order with the predicted order, and confirmed that all nine public checks passed.
