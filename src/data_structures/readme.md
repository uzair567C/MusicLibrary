# Audio library data structures

The CLI uses `DynamicArray<Track>` for storage, `HashMap<int>` for ID lookup, a doubly linked list per playlist, `QueueSLL<int>` for upcoming tracks, `StackSLL<int>` for recent listening and `MaxHeap<int>` for the most played tracks.

See the [refactoring log](../../refactoring.md) for the source of each structure, changes and running times. The [project README](../../README.md) covers building the CLI and running the DSA tests.
