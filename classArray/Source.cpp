#include <iostream>
using namespace std;
template <typename T>
class Array
{
private:
	int N;
	T* arr;
	int grow;
	int count;
public:
	Array() {
		N = 0;
		arr = nullptr;
		grow = 1;
		count = 0;
	}
	Array(int size) {
		grow = 1;
		count = 0;
		N = size;
		if (size > 0) {
			arr = new T[size];
			for (int i = 0; i < size; i++) {
				arr[i] = {};
			}
		}
		else {
			arr = nullptr;
			N = 0;
		}
	}
	~Array() {
		delete[] arr;
	}
	int GetSize() {
		return N;
	}

	void SetSize(int newSize, int newGrow = 1) {
		if (newSize < 0) {
			cout << "error" << endl;
			return;
		}
		grow = newGrow;
		if (newSize == N) {
			return;
		}
		T* newArr = new T[newSize];
		if (newSize < count) {
			for (int i = 0; i < newSize; i++) {
				newArr[i] = arr[i];
			}
			count = newSize;
		}
		else {
			for (int i = 0; i < count; i++) {
				newArr[i] = arr[i];
			}
			for (int i = count; i < newSize; i++) {
				newArr[i] = {};
			}
		}
		delete[] arr;
		arr = newArr;
		N = newSize;
	}

	void Add(T value) {
		if (count >= N) {
			SetSize(N + grow, grow);
		}
		arr[count] = value;
		count++;
	}
	Array(Array&& obj) noexcept {
		this->N = obj.N;
		this->arr = obj.arr;
		this->grow = obj.grow;
		this->count = obj.count;
		obj.N = 0;
		obj.arr = nullptr;
		obj.grow = 1;
		obj.count = 0;
	}
	Array& operator=(Array&& obj) noexcept {
		if (this != &obj) {
			delete[] arr;
			this->N = obj.N;
			this->arr = obj.arr;
			this->grow = obj.grow;
			this->count = obj.count;
			obj.N = 0;
			obj.arr = nullptr;
			obj.grow = 1;
			obj.count = 0;
		}
		return *this;
	}
	int GetUpperBound() {
		return count - 1;
	}
	bool IsEmpty() {
		if (count > 0) {
			return 0;
		}
		else {
			return 1;
		}
	}
	void FreeExtra() {
		if (count < N) {
			if (count > 0) {
				T* newArr = new T[count];
				for (int i = 0; i < count; i++) {
					newArr[i] = arr[i];
				}
				delete[] arr;
				arr = newArr;
				N = count;
			}
			else {
				delete[] arr;
				arr = nullptr;
				N = 0;
			}
		}
	}
	void RemoveAll() {
		delete[] arr;
		arr = nullptr;
		N = 0;
		count = 0;
	}
	T GetAt(int index) {
		if (index < 0 || index >= count) {
			return T();
		}
		return arr[index];
	}
	T* GetData() {
		return arr;
	}
	void Append(const Array& obj) {
		for (int i = 0; i < obj.count; i++) {
			Add(obj.arr[i]);
		}
	}
	void SetAt(int index, T elem) {
		if (index < 0 || index >= N) {
			cout << "Error" << endl;
			return;
		}
		if (index >= count) {
			count = index + 1;
		}
		arr[index] = elem;
	}
	void InsertAt(int index, T elem) {
		if (index < 0 || index > count) {
			cout << "Error: Invalid index" << endl;
			return;
		}
		if (count >= N) {
			SetSize(N + grow, grow);
		}
		for (int i = count; i > index; i--) {
			arr[i] = arr[i - 1];
		}
		arr[index] = elem;
		count++;
	}
	void RemoveAt(int index) {
		if (index < 0 || index >= N) {
			cout << "Error" << endl;
			return;
		}
		for (int i = index; i < count-1; i++) {
			arr[i] = arr[i + 1];
		}
		count--;
		if (count > 0) {
			arr[count] = T();
		}
	}
};

int main() {
	Array<int> arr1;
	Array<int> arr2(2);
	arr2.Add(10);

}

