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
	String() : _size{ 0 }, _capacity{ 1 }
	{
		_data = std::make_unique<char[]>(_capacity);
		_data[0] = '\0';
		std::cout << "default constructor called.\n";
	}
	//String a("") or a = ""
	String(const char* str) : _size{ 0 }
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
	// String b = a;
	String(const String& str)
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
	//String a = move(b);
	String(String&& str) noexcept
	{
		std::cout << "move constructor called.\n";
		_size = str._size;
		_capacity = str._capacity;

		_data = std::move(str._data);

		str._size = 0;
		str._capacity = 0;
	}
	//a = b;
	String& operator=(const String& str)
	{
		std::cout << "copy assignment operator.\n";
		if (this == &str)
			return *this;

		_size = str._size;
		_capacity = str._capacity;

		_data = std::make_unique<char[]>(_capacity);
		for (size_t idx = 0; idx <= _size; idx++)
		{
			_data[idx] = str._data[idx];
		}

		return *this;
	}
	//a = move(b);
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

	char& operator[](const int index)
	{
		if (index < 0 || index > _size)
		{
			throw std::out_of_range("Segmentation Fault!\n");
		}
		return _data[index];
	}

	String operator+(const String& str)
	{
		std::cout << "operator+ called\n";
		String result;
		result._size = this->_size + str._size;
		result._capacity = result._size + 1;

		result._data = std::make_unique<char[]>(result._capacity);
		for (int i = 0; i < this->_size; i++)
		{
			result._data[i] = this->_data[i];
		}
		for (int i = 0; i < str._size; i++)
		{
			result._data[this->_size + i] = str._data[i];
		}
		result._data[result._size] = '\0';
		return result;
	}

	String operator+=(const String& str)
	{
		std::cout << "operator+= called\n";
		*this = *this +str;
		return *this;
	}

	bool operator==(const String& str) const
	{
		if (this == &str)
			return true;
		if (_size != str._size) 
			return false;
		for (size_t i = 0; i < _size; ++i)
		{
			if (_data[i] != str._data[i]) return false;
		}
		return true;
	}

	size_t size();
	void display();
	void append(String const &newStr);
	int find(String const &str, int startPos = 0)const;
	String substr(int pos, int len = 0)const;
	const char* begin()const;
	const char* end()const;

	~String() = default;
};

size_t String::size()
{
	return _size;
}

void String::display()
{
	if (_size > 0)
		std::cout << _data.get() << "\n";
}

void String::append(String const &str)
{
	*this = *this + str;
}

int String::find(String const& str, int startPos)const
{
	int result = -1;
	if (str._size > 0 && this->_size > 0)
	{
		for (int i = startPos; i < this->_size - str._size + 1 ; i++)
		{
			int j = 0;
			for (; j < str._size; j++)
			{
				if (str._data[j] != this->_data[i + j])
				{
					break;
				}
			}
			if (j == str._size)
			{
				result = i;
				break;
			}
		}
	}
	return result;
}

String String::substr(int pos, int len)const
{
	int newSize = 0, newCapacity = 1;
	String result;
	if (pos == this->_size)
	{
		result._data = std::make_unique<char[]>(1);
	}
	else if (pos > this->_size)
	{
		throw std::out_of_range("Position out of range!\n");
	}
	else
	{
		newSize = (this->_size - pos);
		if (!len)
		{
			len = this->_size;
		}
		newSize = (newSize > len) ? len : newSize;
		newCapacity = newSize + 1;
		result._data = std::make_unique<char[]>(newCapacity);
		for (int idx = 0; idx < newSize; idx++)
		{
			result._data[idx] = this->_data[idx + pos];
		}
	}
	result._data[newSize] = '\0';
	result._size = newSize;
	result._capacity = newCapacity;
	return result;
}

const char* String::begin()const
{
	return &_data[0];
}

const char* String::end()const
{
	return &_data[0] + _size;
}