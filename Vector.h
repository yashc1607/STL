#pragma once
#include <iostream>
#include <initializer_list>
#include <memory>

using namespace std;

template <typename T> class Vector
{
private:
	int m_size;
	//T* m_data;
	unique_ptr<T[]> m_data;


public:
	Vector() : m_size(0), m_data(nullptr) {
		cout << "default constructor called with size 0 and data nullptr.\n";
	}

	Vector(initializer_list<T> data)
	{
		m_size = data.size();
		cout << "size allocated: " << m_size << endl;

		m_data = make_unique<T[]>(m_size);
		//m_data = new T[m_size];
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

	void push_back(T value);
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
}

template<typename T>
void Vector<T>::push_back(T value)
{
	cout << "pushing value:" << value << " into vector\n";
	T *new_mdata = new T[m_size + 1];
	for (int idx = 0; idx < m_size; idx++)
	{
		new_mdata[idx] = m_data[idx];
	}
	new_mdata[m_size++] = value;
	delete[]m_data;
	m_data = new_mdata;
}