#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <algorithm>
#include <stdexcept>

constexpr int MAX_STACK_SIZE = 1000000;

template <typename T>
class Stack {
private:
	int maxSize;
	int topIdx;
	T* pMem;
public:
	explicit Stack(int maxSize = 1) : maxSize(maxSize), topIdx(-1) {
		if (maxSize <= 0 || maxSize > MAX_STACK_SIZE) {
			throw std::out_of_range("Incorrect stack size");
		}
		pMem = new T[maxSize];
	}
	Stack(const Stack& st) : maxSize(st.maxSize), topIdx(st.topIdx), pMem(new T[maxSize]) {
		std::copy(st.pMem, st.pMem + st.topIdx + 1, pMem);
	}
	Stack(Stack&& st) noexcept : maxSize(st.maxSize), topIdx(st.topIdx), pMem(st.pMem) {
		st.maxSize = 0;
		st.topIdx = -1;
		st.pMem = nullptr;
	}
	~Stack() {
		delete[] pMem;
	}

	Stack& operator=(const Stack& st) {
		if (this == &st) return *this;

		T* newPMem = new T[st.maxSize]; 
		try {
			std::copy(st.pMem, st.pMem + st.topIdx + 1, newPMem);
		}
		catch (...) {
			delete[] newPMem;
			throw;
		}

		delete[] pMem;
		pMem = newPMem;
		maxSize = st.maxSize;
		topIdx = st.topIdx;

		return *this;
	}

	Stack& operator=(Stack&& st) noexcept {
		if (this == &st) return *this;

		maxSize = st.maxSize;
		topIdx = st.topIdx;
		delete[] pMem;
		pMem = st.pMem;

		st.maxSize = 0;
		st.topIdx = -1;
		st.pMem = nullptr;

		return *this;
	}

	int capacity() const noexcept {
		return maxSize;
	}

	int size() const noexcept { 
		return topIdx + 1; 
	}

	bool isEmpty() const noexcept {
		return topIdx == -1;
	}

	bool isFull() const noexcept {
		return topIdx == maxSize - 1;
	}

	void push(const T& elem) {
		if (isFull()) {
			throw std::overflow_error("Stack is full!");
		}
		pMem[++topIdx] = elem;
	}

	void pop() {
		if (isEmpty()) {
			throw std::underflow_error("Stack is empty!");
		}
		topIdx--;
	}

	T top() const {
		if (isEmpty()) {
			throw std::underflow_error("Stack is empty!");
		}
		return pMem[topIdx];
	}

	bool operator== (const Stack& st) const {
		if (maxSize != st.maxSize || topIdx != st.topIdx) {
			return false;
		}

		for (int i = 0; i < topIdx + 1; i++) {
			if (pMem[i] != st.pMem[i]) {
				return false;
			}
		}

		return true;
	}

	bool operator != (const Stack& st) const {
		return !(*this == st);
	}
};

#endif