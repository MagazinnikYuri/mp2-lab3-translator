#pragma once
#include <stdexcept>

template <class T>
class Stack {
	T* data;
	size_t capacity;
	size_t top_ind;
	void reallocate(size_t new_capacity) {
		T* new_data = new T[new_capacity];
		try {
			for (size_t i = 0; i < top_ind; i++) {
				new_data[i] = data[i];
			}
		}
		catch (...) {
			delete[] new_data;
			throw;
		}
		delete[] data;
		data = new_data;
		capacity = new_capacity;
	}

public:
	Stack(size_t c) : capacity(c), top_ind(0) {
		if (c == 0) {
			throw std::invalid_argument("Capacity must be > 0");
		}
		data = new T[capacity];
	}
	~Stack() {
		delete[] data;
	}

	Stack(const Stack& other) : capacity(other.capacity), top_ind(other.top_ind) {
		data = new T[capacity];
		for (size_t i = 0; i < top_ind; i++) {
			data[i] = other.data[i];
		}
	}
	Stack& operator=(const Stack& other) {
		if (this == &other) return *this;

		delete[] data;

		capacity = other.capacity;
		top_ind = other.top_ind;
		data = new T[capacity];

		for (size_t i = 0; i < top_ind; i++) {
			data[i] = other.data[i];
		}
		return *this;
	}
	bool empty() const {
		return top_ind == 0;
	}
	bool full() const {
		return top_ind == capacity;
	}
	size_t size() const {
		return top_ind;
	}
	void push(const T& x) {
		if (full()) {
			reallocate(capacity * 2);
		}
		data[top_ind++] = x;
	}
	void pop() {
		if (empty()) {
			throw std::out_of_range("Stack is empty");
		}
		top_ind--;
	}
	T& top() {
		if (empty()) {
			throw std::out_of_range("Stack is empty");
		}
		return data[top_ind - 1];
	}
	const T& top() const {
		if (empty()) {
			throw std::out_of_range("Stack is empty");
		}
		return data[top_ind - 1];
	}

	void reserve(size_t new_capacity) {
		if (new_capacity > capacity) {
			reallocate(new_capacity);
		}
	}
};