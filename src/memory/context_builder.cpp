// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"

ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {

    ContextPlan plan;
    std::size_t total = 0;
    for (const ContextItem& it : items) total += it.tokens;
    std::vector<bool> keep(items.size(), true);
    if (total > budget) {
    std::size_t recent_start =
        keep_recent >= items.size() ? 0 : items.size() - keep_recent;
        //? shortcut
        //consition ? expression_if_true : expression_if_false
    MinHeap<std::pair<int, std::size_t>> heap;
    for (std::size_t i = 0; i < items.size(); ++i) {
        bool protected_item = items[i].role == Role::System || items[i].pinned || i >= recent_start;
        if (!protected_item) heap.push({drop_rank(items[i].role), i});
    }
    while (total > budget && !heap.empty()) {
        std::pair<int, std::size_t> next = heap.pop();
        keep[next.second] = false;
        total -= items[next.second].tokens;
        }
    }
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (keep[i]) {
            plan.keep.push_back(i);
            plan.total_tokens += items[i].tokens;
        }
    }
    plan.over_budget = plan.total_tokens > budget;
    return plan;
    // done: total the tokens; if they fit, keep everything. Otherwise push
    // every unprotected item onto a MinHeap keyed on (drop_rank(role), index)
    // and pop/drop until the total fits or the heap is empty.
    //
    // Clues:
    //  * Heap entries:  MinHeap<std::pair<int, std::size_t>> heap;
    //    std::pair compares .first, then .second, which is exactly
    //    "lowest rank first, then oldest first".
    //  * "The last keep_recent items" start at index items.size() - keep_recent,
    //    but these are unsigned: if keep_recent > items.size() that
    //    subtraction wraps around to a huge number. Handle that case first.
    //  * A vector<bool> keep(items.size(), true) makes the final pass easy:
    //    collect the indices still marked true, in ascending order.
    //  * total_tokens is the sum of the KEPT items; over_budget is
    //    total_tokens > budget.
    //(void)items;
    //(void)budget;
    //(void)keep_recent;
    //return {};
}
