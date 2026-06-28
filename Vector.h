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
	unique_ptr<T[]> temp_mdata = make_unique<T[]>(m_size + 1);

	for(int idx = 0; idx < m_size; idx++)
	{
		temp_mdata[idx] = move(m_data[idx]);
	}
	cout << m_data[0];
	temp_mdata[m_size++] = value;

	m_data = move(temp_mdata);
}