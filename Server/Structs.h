#pragma once
#include <queue>

template<typename T>
using MinHeap = std::priority_queue<T, std::vector<T>, std::greater<T>>;
template<typename T>
using MaxHeap = std::priority_queue<T>;
