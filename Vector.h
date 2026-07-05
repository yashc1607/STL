#pragma once
#include <iostream>
#include <initializer_list>
#include <memory>

using namespace std;

template <typename T> class Vector
{
private:
	int m_size;
	int m_capacity;
	T* m_begin;
	T* m_end;
	unique_ptr<T[]> m_data;
	void updatePos();
	bool checkSegFault(T* pos);


public:
	Vector() : m_size(0), m_capacity(0), m_begin(nullptr), m_end(nullptr), m_data(nullptr) {
		cout << "default constructor called with size 0 and data nullptr.\n";
	}

	Vector(initializer_list<T> data)
	{
		m_size = data.size();
		m_capacity = m_size * 2;
		cout << "size allocated: " << m_size << endl;

		m_data = make_unique<T[]>(m_capacity);

		int idx = 0;
		for (T value : data)
		{
			m_data[idx++] = value;
		}
		updatePos();
	}

	Vector(const Vector &other_vec)
	{
		m_size = other_vec.m_size;
		m_capacity = other_vec.m_capacity;
		cout << "copy called\n";
		m_data = make_unique<T[]>(m_capacity);

		for (int idx = 0; idx < m_size; idx++)
		{
			m_data[idx] = other_vec.m_data[idx];
		}
		updatePos();
	}

	Vector(Vector&& other_vec) noexcept
	{
		m_size = other_vec.m_size;
		m_capacity = other_vec.m_capacity;
		cout << "move called\n";
		m_data = move(other_vec.m_data);
		updatePos();
		other_vec.m_size = 0;
		other_vec.m_capacity = 0;
		other_vec.updatePos();
	}

	Vector& operator=(const Vector& other_vec)
	{
		if (this == &other_vec)
		{
			return *this;
		}

		m_size = other_vec.m_size;
		m_capacity = other_vec.m_capacity;

		m_data = make_unique<T[]>(m_capacity);
		for (int idx = 0; idx < m_size; idx++)
		{
			m_data[idx] = other_vec.m_data[idx];
		}
		updatePos();
		return *this;
	}

	Vector& operator=(Vector&& other_vec) noexcept
	{
		if (this == &other_vec)
		{
			return *this;
		}

		m_size = other_vec.m_size;
		m_capacity = other_vec.m_capacity;

		m_data = move(other_vec.m_data);
		other_vec.m_size = 0;
		other_vec.m_capacity = 0;
		other_vec.updatePos();
		updatePos();
		return *this;
	}

	T& operator[](const int idx)
	{
		if (idx >= m_size)
		{
			throw out_of_range("Index out of range!");
		}
		return m_data[idx];
	}

	~Vector() = default;

	void display();
	void pop_back();
	void push_back(T value);
	void insert(int pos, T value);
	void clear();
	inline T* begin();
	inline T* end();
	void erase(T* s_pos, T* e_pos = nullptr);
	inline int size();
	void resize(int new_size, int val = 0);
	
};

template<typename T>
void Vector<T>::display()
{
	cout << "Display Data.\n";
	if (m_size)
	{
		for (T *idx = begin(); idx < end(); idx++)
		{
			cout <<*idx << " ";
		}
		cout << endl;
	}
	else
	{
		cout << "Vector Empty!\n";
	}
}

template<typename T>
void Vector<T>::push_back(T value)
{
	cout << "pushing value:" << value << " into vector\n";
	if(m_size == m_capacity)
	{
		m_capacity = (m_capacity == 0) ? 1 : m_capacity * 2;
		cout << "capacity doubled to " << m_capacity << endl;
		unique_ptr<T[]> temp_mdata = make_unique<T[]>(m_capacity);

		for (int idx = 0; idx < m_size; idx++)
		{
			temp_mdata[idx] = move(m_data[idx]);
		}

		m_data = move(temp_mdata);
	}
	m_data[m_size++] = value;
	updatePos();
}

template<typename T>
void Vector<T>::pop_back()
{
	if (m_size)
	{
		m_data[--m_size] = T();
		updatePos();
	}
}

template<typename T>
void Vector<T>::insert(int pos, T value)
{
	if (pos - 1 == size())
	{
		push_back(value);
		return ;
	}
	if (m_size == m_capacity)
	{
		m_capacity = (m_capacity == 0) ? 1 : m_capacity * 2;
	}
	unique_ptr<T[]> temp_mdata = make_unique<T[]>(m_capacity);
	int idx = 0, tmp_idx = 0;
	while (idx < m_size) 
	{
		if (pos - 1 == tmp_idx)
		{
			temp_mdata[tmp_idx++] = value;
		}
		temp_mdata[tmp_idx++] = move(m_data[idx++]);
	}
	m_size++;
	m_data = move(temp_mdata);
	updatePos();
	display();
}

template<typename T>
void Vector<T>::clear() {
	if (m_size > 0) {
		m_size = 0;
		m_data = nullptr;
		updatePos();
	}
}

template<typename T>
bool Vector<T>::checkSegFault(T* pos)
{
	if (pos && (pos < begin() || pos > end())) {
		throw runtime_error("segmentation fault!\n");
		return true;
	}
	return false;
}

template<typename T>
T* Vector<T>::begin()
{
	return m_begin;
}

template<typename T>
T* Vector<T>::end()
{
	return m_end;
}

template<typename T>
void Vector<T>::updatePos()
{
	if (m_size > 0)
	{
		m_begin = &m_data[0];
		m_end = &m_data[m_size];
	}
	else
	{
		m_begin = nullptr;
		m_end = nullptr;
	}
}

template<typename T>
int Vector<T>::size()
{
	updatePos();
	return (end() - begin());
}

template<typename T>
void Vector<T>::erase(T* s_pos, T* e_pos)
{
	checkSegFault(s_pos);
	checkSegFault(e_pos);
	int j = 0;
	unique_ptr<T[]>temp_data = make_unique<T[]>(m_capacity);
	if (!e_pos)
	{
		for (int i = 0; i < size(); i++)
		{
			if (begin() + i == s_pos)
			{
				continue;
			}
			temp_data[j++] = move(m_data[i]);
		}
		m_size--;
	}
	else
	{
		int count = 0;
		for ( int i = 0; i < size(); i++)
		{
			if (begin() + i >= s_pos && begin() + i < e_pos)
			{
				count++;
				continue;
			}
			temp_data[j++] = move(m_data[i]);
		}
		m_size -= count;
	}
	m_data = move(temp_data);
	updatePos();
}

template<typename T>
void Vector<T>::resize(int new_size, int val)
{
	if (new_size < 0)
	{
		throw runtime_error("length error!");
	}
	else if (new_size == 0)
	{
		clear();
	}
	else 
	{
		m_capacity = (m_capacity < new_size) ? new_size * 2 : m_capacity;
		unique_ptr<T[]> temp_mdata = make_unique<T[]>(m_capacity);
		for (int idx = 0; idx < new_size; idx++)
		{
			cout << "for::"<<idx<<"<"<<size()<<"\n";
			if(idx < size())
			{
				cout << "if\n";
				temp_mdata[idx] = move(m_data[idx]);
			}
			else 
			{
				cout << "else\n";
				temp_mdata[idx] = val;
			}
		}
		m_size = new_size;
		m_data = move(temp_mdata);
		updatePos();
	}
	
}