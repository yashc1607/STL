#pragma once
#include <iostream>
#include <memory>

class String
{
private:
	std::unique_ptr<char[]> _data;
	size_t _size;
	size_t _capacity;

public:
	String(): _data{nullptr}, _size{0}, _capacity{0}
	{
		std::cout << "default constructor called.\n";
	}

	String(const char* str): _size{0}
	{
		std::cout << "parameterized constructor called.\n";
		while (str[_size] != '\0')
		{
			_size++;
		}
		_capacity = _size + 1;
		_data = std::make_unique<char[]>(_capacity);

		for (int i = 0; i < _size; i++)
		{
			_data[i] = str[i];
		}
		_data[_size] = '\0';
	}

	String(const String &str)
	{
		std::cout << "copy constructor called.\n";
		_size = str._size;
		_capacity = str._capacity;

		_data = std::make_unique<char[]>(_capacity);
		for (int idx = 0; idx <= _size; idx++)
		{
			_data[idx] = str._data[idx];
		}
	}

	String(String&& str) noexcept
	{
		std::cout << "move constructor called.\n";
		_size = str._size;
		_capacity = str._capacity;

		_data = std::move(str._data);

		str._size = 0;
		str._capacity = 0;
	}

	String& operator=(String& str)
	{
		std::cout << "copy assignment operator.\n";
		if (this == &str)
			return *this;

		_size = str._size;
		_capacity = str._capacity;

		_data = std::make_unique<char[]>(_capacity);
		for (int idx = 0; idx <= _size; idx++)
		{
			_data[idx] = str._data[idx];
		}

		return *this;
	}

	String& operator=(String&& str) noexcept
	{
		std::cout << "move assignment operator.\n";
		if (this == &str)
			return *this;

		_size = str._size;
		_capacity = str._capacity;

		_data = std::move(str._data);
		str._size = 0;
		str._capacity = 0;

		return *this;
	}

	size_t size();
	void display();

	~String() = default;
};

size_t String::size()
{
	return _size;
}

void String::display()
{
	if(_size>0)
	std::cout << _data.get() << "\n";
}