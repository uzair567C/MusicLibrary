# Audio library data structures

| Structure | Use |
|---|---|
| DynamicArray | Track records, playlist pointers and search results |
| HashMap | Track ID to current array position |
| TitleIndex | Skip list ordered by title and then ID for prefix suggestions |
| DoublyLinkedList | Circular playlist order and the active looping copy |
| QueueSLL | Upcoming tracks |
| StackSLL | History and previous tracks |
| MinHeap | Up to ten most played tracks, with one extra slot during insertion |
| MaxHeap and StackArray | Standalone demonstrations |

See the [project guide](../../README.md), [refactoring log](../../refactoring.md) and [report diagrams](../../docs/Report.pdf).
