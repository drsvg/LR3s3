#include <benchmark/benchmark.h>
#include "Array.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "CompleteBinaryTree.h"

static void BM_ArrayPushBack(benchmark::State& state) {
    for (auto _ : state) {
        Array arr;
        for (int i = 0; i < state.range(0); ++i)
            arr.push_back(i);
    }
}
BENCHMARK(BM_ArrayPushBack)->Arg(100);

static void BM_SinglyPushBack(benchmark::State& state) {
    for (auto _ : state) {
        SinglyLinkedList l;
        for (int i = 0; i < state.range(0); ++i)
            l.push_back(i);
    }
}
BENCHMARK(BM_SinglyPushBack)->Arg(1000);

static void BM_DoublyPushBack(benchmark::State& state) {
    for (auto _ : state) {
        DoublyLinkedList l;
        for (int i = 0; i < state.range(0); ++i)
            l.push_back(i);
    }
}
BENCHMARK(BM_DoublyPushBack)->Arg(1000);

static void BM_QueuePushPop(benchmark::State& state) {
    for (auto _ : state) {
        Queue q;
        for (int i = 0; i < state.range(0); ++i) q.push(i);
        for (int i = 0; i < state.range(0); ++i) q.pop();
    }
}
BENCHMARK(BM_QueuePushPop)->Arg(1000);

static void BM_StackPushPop(benchmark::State& state) {
    for (auto _ : state) {
        Stack s;
        for (int i = 0; i < state.range(0); ++i) s.push(i);
        for (int i = 0; i < state.range(0); ++i) s.pop();
    }
}
BENCHMARK(BM_StackPushPop)->Arg(1000);

static void BM_HashLinear(benchmark::State& state) {
    for (auto _ : state) {
        HashTable h;
        for (int i = 0; i < 10; ++i) h.insertLinear(i);
    }
}
BENCHMARK(BM_HashLinear);

static void BM_HashDouble(benchmark::State& state) {
    for (auto _ : state) {
        HashTable h;
        for (int i = 0; i < 10; ++i) h.insertDouble(i);
    }
}
BENCHMARK(BM_HashDouble);

static void BM_TreeInsert(benchmark::State& state) {
    for (auto _ : state) {
        CompleteBinaryTree t;
        for (int i = 0; i < state.range(0); ++i)
            t.insert(i);
    }
}
BENCHMARK(BM_TreeInsert)->Arg(100);

BENCHMARK_MAIN();