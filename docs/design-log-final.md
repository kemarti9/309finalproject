# Final Project Design Log
**Author:** <Kennedy Martin> · **P2 code used:** <instructor reference> · **P3 code used:** <my own>
**Tools used:** <AI assistant for explaining the spec, debugging, and polishing design log>
## 1. LRU cache: why get and put are O(1)

Pointer changes for a hit on a middle node called Middle:
Prev -> next = Next;
Next->prev = Prev;
Middle->prev = nullptr;
Middle->next = head_;
head_->prev = Middle;
head_ = Middle;

Pointer changes for a put that evicts a node called Evict:
evict = tail_
tail_ = evict->prev
tail_->next = nullptr;
map_.erase(evict->key);
new_node->prev = nullptr;
new_node->next = head_; 
head_->prev = new_node;
head_ = new_node;

The LRU cache is a doubly linked list. The most recently used item is head and the least recently used item is tail. Unordered_map maps each key to a node. 

Get uses the hash map to find the node and the doubly linked list to move the node to the front. Put uses the hash map to see if the key already exists and the doubley linked list to insert or remove the head or tail. Thus, the combination of the hash map, doubly linked list, and tail allow for the get and put to be O(1). 

## 2. Heap and top_k
top_k keeps a min-heap holding the k best items seen. The worst of those are on tip. Each of the n items causes a maximum of one push and one pop. One push costs O(log k) and one pop costs O(log k). The maximum size is k and an item thats worse than the top item is skipped after one comparison. Therefore, the time is O(n log k) and the extra space is O(k).The test shows that top_k with 100,000 values and a k =10 took 9.290 ms and a std::sort with 100,000 values took 71.202 ms.

## 3. BST height
Inserting ids 1 to 1,000 in order produced a height of 1000 whereas inserting shuffled produced a height of 21.

Sequential ids degenerate the tree because every new id is larger than the ids before it. So every insert follows the right child all the way down until a new level is added. Because there are never any left inserts, the tree is functionally a vertical linked list, changing find from O(log n) to O(n). AVL rotations after each insert or remove would fix it by balancing the tree.


## 4. Three colors in DFS

Consider vertices A,B,C with directed edges A->B, B->C, and A->C. Starting at A and visiting B walks all the way from A to C, where C is marked as visited. When DFS backtracks to A, it sees that C is already marked as visited and reports a cycle. This report is incorrect because all the edges point forward.

Consider vertices A,B,C with directed edges A->B, B->C, and A->C again. This time, starting at A and walking to B turns A, B, and C gray, then C and B black. When DFS backtracks to A and checks A->C, it sees that C is black and does not report a cycle. This is correct.


## 5. Inverted index vs. linear scan
| documents | index (ms/query) | linear (ms/query) |
|-----------|------------------|-------------------|
| 100       |             .1428|             1.2292|
| 1,000     |             .8234|            12.3583|
| 5,000     |            4.5173|            66.9718|

Both the inverted index scan and linear scan scale proportionally with the number of documents, about O(N). The inverted scan is consistently faster than the linear scan.

## 6. Threat model
A script run can do anything the user account can do. The chain trusts whoever answers the confirmation prompt. The program does not defend against mal intent from a user, or a malicious program thats built completely from allowlisted programs. The program does defend from unnapproved programs and commands.
## 7. What I would design differently
Because memory ids are assigned in increasing order, the bst always assigns a new id to the right of the tree. This creates a tall organizational structure, where find may need to walk down the entire line. Next time I would make the bst more like an avl, rotating after each insert. I would need to code four rotation cases for this, but the find time would be O(log n) wihich is much faster than O(n). 