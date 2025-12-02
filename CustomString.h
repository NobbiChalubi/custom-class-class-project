#pragma once
#ifndef CUSTOMSTRING_H
#define CUSTOMSTRING_H
#include <iostream>
#include <ostream>

//      Project #2
// Project: String class recreation including a few functions and optimizations.
// Date started: 11/27/25
// Date finished: 11/30/25
/* Concepts learned : Buffer, small string optimization, reinforcing concepts like move semantics and operators.*/

class CustomString {
private:
	static const size_t bufferCapacity = 16;
	union {
		char* data = nullptr;
		char buffer[bufferCapacity];
	};
	size_t size = 0;
	size_t capacity = 0;
public:

	CustomString(const char* text) {
		const char* it = text;
		while (*it != '\0') {
			size++;
			it++;
		}
		if (size <= 15) {
			capacity = bufferCapacity;
		}
		else {
			capacity = (size + 1) * 1.5;
			data = new char[capacity];
		}

		it = text;
		int index = 0;
		while (text[index] != '\0') {
			getDataPtr()[index] = text[index];
			index++;
		}


		getDataPtr()[index] = '\0';
	}

	//dont make a shallow copy the default copy constructor already does that, when on goes out of scope the other gets it memory freed
	//instead use a deep copy so each object has its own separate memory when one dies the other is unaffected
	CustomString(const CustomString& other) {
		//since this is a constructor other goes on the right side it
		this->size = other.size;
		this->capacity = other.capacity;
		int index = 0;
		if (!other.isUsingBuffer()) { char* newData = new char[this->capacity]; data = newData; newData = nullptr; }
		while (other.getDataPtr()[index] != '\0') {
			(other.isUsingBuffer() ? this->buffer : this->data)[index] = other.getDataPtr()[index];
			index++;
		}
		getDataPtr()[index] = '\0';
	}

	char* getDataPtr() {//overloaded function low editing data we get from this and using read only functons will work
		return isUsingBuffer() ? buffer : data;
	}

	const char* getDataPtr() const { //overloaded function line now line 66 will work with the while loop because its a const function
		return isUsingBuffer() ? buffer : data;
	}

	bool isUsingBuffer()const {
		return this->capacity <= 16;
	}

	//makes shallow copy and sets other pointer to null to save resources
	CustomString(CustomString&& other) noexcept {

		this->size = other.size;
		this->capacity = other.capacity;
		int it = 0;
		if (other.isUsingBuffer()) {
			while (other.buffer[it] != '\0') {
				this->buffer[it] = other.buffer[it];
				it++;
			}
			buffer[it] = '\0';
		}
		else {
			this->data = other.data;
			other.data = nullptr;
		}
	}

	~CustomString() {
		if (!isUsingBuffer()) {
			delete[] data;
			data = nullptr;
		}
	}


	bool empty() const {
		if (size == 0) { return true; }
		else { return false; }
	}

	size_t length() const/*const at the end of a function promises not to change member values*/ {
		return size;
	}

	char operator[](int index) {
		if (index <= size && index >= 0) { return getDataPtr()[index]; }
		else{ throw std::runtime_error("Out of range."); }
	}

	CustomString operator+=(const CustomString other) {
		if ((this->size + other.size) >= bufferCapacity) {
			this->size += other.size;
			this->capacity = this->size * 1.5;
			int it = 0;
			int it2 = 0;
			char* newArr = new char[capacity];
			while (this->getDataPtr()[it] != '\0') {
				newArr[it] = this->getDataPtr()[it];
				++it;
			}
			while (other.getDataPtr()[it2] != '\0') {
				newArr[it] = other.getDataPtr()[it2];
				++it; ++it2;
			}
			newArr[it] = '\0';
			if (!this->isUsingBuffer()) { delete data; }
			this->data = newArr;
			newArr = nullptr;
			return this->data;
		}
		else {
			int index = 0;
			int startPos = this->size;
			while (other.buffer[index] != '\0') {
				this->buffer[startPos + index] = other.buffer[index];
				++index;
				++size;
			}
			this->buffer[startPos + index] = '\0';
			return this->buffer;
		}
	}

	CustomString operator+(CustomString other) {
		if ((this->size + other.size) >= bufferCapacity) {
			size_t capacity = (this->size + other.size) * 1.5;
			int it = 0;
			int it2 = 0;
			char* newArr = new char[capacity];
			while (this->getDataPtr()[it] != '\0') {
				newArr[it] = this->getDataPtr()[it];
				++it;
			}
			while (other.getDataPtr()[it2] != '\0') {
				newArr[it] = other.getDataPtr()[it2];
				++it; ++it2;
			}
			newArr[it] = '\0';
			return newArr;
		}
		else {
			int index = 0;
			int startPos = this->size;
			char newbuffer[bufferCapacity];
			while (this->buffer[index] != '\0') {
				newbuffer[index] = this->buffer[index];
				++index;
			}
			index = 0;
			while (other.buffer[index] != '\0') {
				newbuffer[startPos + index] = other.buffer[index];
				++index;
			}
			newbuffer[startPos + index] = '\0';
			return newbuffer;
		}
	}

	CustomString operator=(CustomString other) {
		this->size = other.size;
		this->capacity = other.capacity;
		int index = 0;
		if (!this->isUsingBuffer()) { delete[] data; }//incase for example they were using string before without buffer and then set it to lets say a buffer when it destructs the delete wont run since it fails boolean
		if (!other.isUsingBuffer()) { char* newData = new char[this->capacity]; data = newData; newData = nullptr; }
		while (other.getDataPtr()[index] != '\0') {
			(other.isUsingBuffer() ? this->buffer : this->data)[index] = other.getDataPtr()[index];
			index++;
		}
		getDataPtr()[index] = '\0';
		return *this;
	}


	friend std::ostream& operator<<(std::ostream& os, const CustomString&/*without a & symbol c++ will make a copy of the object instead of editing old one to pass to this function and after the 
		function the destructor for that copy runs deleting the memory and later when your destructor runs it tries deleting already freed memory*/ text) {/*returns a ostream object so it can be 
		modified and chained, if you didnt it would return a copy and copys wouldnt work with cout same goes for the other way around*/
		os << text.getDataPtr();//uses ostreams operator since it knows how to handle it 

		return os;
	}


};

#endif