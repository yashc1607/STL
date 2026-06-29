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
	unique_ptr<T[]> m_data;


public:
	Vector() : m_size(0), m_capacity(0), m_data(nullptr) {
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
	}

	~Vector()
	{
		m_size = 0;
	}

	void display();
	void pop_back();
	void push_back(T value);
	void insert(int pos, T value);
	void clear();
	int begin();
	int end();
	bool checkSegFault(int pos);
	template<typename T, typename... Args>
	bool checkSegFault(int pos, Args... remArgs);
	void erase(int s_pos, int e_pos);
};

template<typename T>
void Vector<T>::display()
{
	cout << "Display Data.\n";
	if (m_size)
	{
		for (int idx = 0; idx < m_size; ++idx)
		{
			cout <<m_data[idx] << " ";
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
}

template<typename T>
void Vector<T>::pop_back()
{
	if (m_size)
	{
		m_data[--m_size] = T();
	}
}

template<typename T>
void Vector<T>::insert(int pos, T value)
{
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
	display();
}

template<typename T>
void Vector<T>::clear() {
	if (m_size > 0) {
		m_size = 0;
		m_capacity = 0;
		m_data = nullptr;
	}
}

template<typename T, typename... Args>
bool Vector<T>::checkSegFault(int pos, Args... remArgs)
{

}

template<typename T>
bool Vector<T>::checkSegFault(int pos)
{

}

template<typename T>
int Vector<T>::begin()
{
	return (m_size >= 0) ? 0 : -1;
}

template<typename T>
int Vector<T>::end()
{
	return (m_size >= 0) ? m_size - 1 : -1;
}
