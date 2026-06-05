#include <ostream>
#include <stdexcept>
#include <utility>
#include "/home/luu/Desktop/bmstu_cpp_course/tasks/bmstu_abstract_iterator/task_abstract_iterator/abstract_iterator.h"
#include "array_ptr.h"

namespace bmstu
{
template <typename T>
class simple_vector
{
   public:
	class iterator
		: public abstract_iterator<iterator, T, std::contiguous_iterator_tag>
	{
	   public:
		using base =
			abstract_iterator<iterator, T, std::contiguous_iterator_tag>;
		using typename base::difference_type;
		using typename base::pointer;
		using typename base::reference;

		iterator() = default;
		iterator(const iterator& other) : ptr_(other.ptr_) {}
		iterator(std::nullptr_t) noexcept : ptr_(nullptr) {}

		iterator(iterator&& other) noexcept : ptr_(other.ptr_)
		{
			other.ptr_ = nullptr;
		}

		explicit iterator(pointer ptr) : ptr_(ptr) {}

		iterator& operator++() override
		{
			++ptr_;
			return *this;
		}

		iterator& operator--() override
		{
			--ptr_;
			return *this;
		}

		iterator operator++(int) override
		{
			iterator tmp = *this;
			++ptr_;
			return tmp;
		}

		iterator operator--(int) override
		{
			iterator tmp = *this;
			--ptr_;
			return tmp;
		}

		iterator& operator+=(const difference_type& n) override
		{
			ptr_ += n;
			return *this;
		}

		iterator& operator-=(const difference_type& n) override
		{
			ptr_ -= n;
			return *this;
		}

		iterator operator+(const difference_type& n) const override
		{
			return iterator(ptr_ + n);
		}

		iterator operator-(const difference_type& n) const override
		{
			return iterator(ptr_ - n);
		}

		reference operator*() const override { return *ptr_; }

		pointer operator->() const override { return ptr_; }

		bool operator==(const iterator& other) const override
		{
			return ptr_ == other.ptr_;
		}

		bool operator!=(const iterator& other) const override
		{
			return ptr_ != other.ptr_;
		}

		explicit operator bool() const override { return ptr_ != nullptr; }

		difference_type operator-(const iterator& other) const override
		{
			return ptr_ - other.ptr_;
		}

		friend pointer to_address(const iterator& it) noexcept
		{
			return it.ptr_;
		}

		iterator& operator=(const iterator& other)
		{
			if (this != &other)
			{
				ptr_ = other.ptr_;
			}
			return *this;
		}

		iterator& operator=(iterator&& other) noexcept
		{
			if (this != &other)
			{
				ptr_ = other.ptr_;
				other.ptr_ = nullptr;
			}
			return *this;
		}

		iterator& operator=(std::nullptr_t) noexcept
		{
			ptr_ = nullptr;
			return *this;
		}

		friend bool operator==(const iterator& lhs, std::nullptr_t)
		{
			return lhs.ptr_ == nullptr;
		}

		friend bool operator==(std::nullptr_t, const iterator& rhs)
		{
			return rhs.ptr_ == nullptr;
		}

	   private:
		pointer ptr_ = nullptr;
	};

	simple_vector() noexcept = default;
	~simple_vector() { clear(); }

	simple_vector(std::initializer_list<T> init) noexcept
		: data_(init.size()), size_(init.size()), capacity_(init.size())
	{
		size_t i = 0;
		for (const auto& val : init)
		{
			data_.get()[i++] = val;
		}
	}

	simple_vector(const simple_vector& other)
		: data_(other.size_), size_(other.size_), capacity_(other.size_)
	{
		for (size_t i = 0; i < size_; ++i)
		{
			data_.get()[i] = other.data_.get()[i];
		}
	}

	simple_vector(simple_vector&& other) noexcept
		: data_(std::move(other.data_)),
		  size_(other.size_),
		  capacity_(other.capacity_)
	{
		other.size_ = 0;
		other.capacity_ = 0;
	}

	simple_vector& operator=(const simple_vector& other)
	{
		if (this != &other)
		{
			if (capacity_ < other.size_)
			{
				array_ptr<T> new_data(other.size_);
				for (size_t i = 0; i < other.size_; ++i)
				{
					new_data.get()[i] = other.data_.get()[i];
				}
				data_ = std::move(new_data);
				capacity_ = other.size_;
			}
			else
			{
				for (size_t i = 0; i < other.size_; ++i)
				{
					data_.get()[i] = other.data_.get()[i];
				}
			}
			size_ = other.size_;
		}
		return *this;
	}

	simple_vector(size_t size, const T& value = T{})
		: data_(size), size_(size), capacity_(size)
	{
		for (size_t i = 0; i < size_; ++i)
		{
			data_.get()[i] = value;
		}
	}

	iterator begin() noexcept { return iterator(data_.get()); }

	iterator end() noexcept { return iterator(data_.get() + size_); }

	using const_iterator = iterator;

	const_iterator begin() const noexcept { return iterator(data_.get()); }

	const_iterator end() const noexcept
	{
		return iterator(data_.get() + size_);
	}

	typename iterator::reference operator[](size_t index) noexcept
	{
		return data_.get()[index];
	}

	typename const_iterator::reference operator[](size_t index) const noexcept
	{
		return data_.get()[index];
	}

	typename iterator::reference at(size_t index)
	{
		if (index >= size_)
		{
			throw std::out_of_range("Index out of range");
		}
		return data_[index];
	}

	typename const_iterator::reference at(size_t index) const
	{
		if (index >= size_)
		{
			throw std::out_of_range("Index out of range");
		}
		return data_[index];
	}

	size_t size() const noexcept { return size_; }

	size_t capacity() const noexcept { return capacity_; }

	void swap(simple_vector& other) noexcept
	{
		data_.swap(other.data_);
		size_t tmp_size = size_;
		size_ = other.size_;
		other.size_ = tmp_size;

		size_t tmp_cap = capacity_;
		capacity_ = other.capacity_;
		other.capacity_ = tmp_cap;
	}

	friend void swap(simple_vector& lhs, simple_vector& rhs) noexcept
	{
		lhs.swap(rhs);
	}

	void reserve(size_t new_cap)
	{
		if (new_cap > capacity_)
		{
			array_ptr<T> new_data(new_cap);
			T* src = data_.get();
			T* dst = new_data.get();
			for (size_t i = 0; i < size_; ++i)
			{
				dst[i] = src[i];
			}
			data_.swap(new_data);
			capacity_ = new_cap;
		}
	}

	void resize(size_t new_size)
	{
		if (new_size > size_)
		{
			if (new_size > capacity_)
			{
				reserve(new_size);
			}
			for (size_t i = size_; i < new_size; ++i)
			{
				data_.get()[i] = T{};
			}
			size_ = new_size;
		}
		else if (new_size < size_)
		{
			size_ = new_size;
		}
	}

	iterator insert(const_iterator where, T&& value)
	{
		size_t index = where - begin();
		if (size_ == capacity_)
		{
			reserve(capacity_ == 0 ? 1 : capacity_ * 2);
		}

		for (size_t i = size_; i > index; --i)
		{
			data_.get()[i] = std::move(data_.get()[i - 1]);
		}

		data_.get()[index] = std::move(value);
		++size_;

		return begin() + index;
	}

	iterator insert(const_iterator where, const T& value)
	{
		T temp = value;
		return insert(where, std::move(temp));
	}

	void push_back(T&& value)
	{
		if (size_ >= capacity_)
		{
			size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
			auto new_data = array_ptr<T>(new_cap);
			for (size_t i = 0; i < size_; ++i)
			{
				new_data[i] = std::move(data_[i]);
			}
			new_data[size_] = std::move(value);
			++size_;
			capacity_ = new_cap;
			std::swap(new_data, data_);
			return;
		}
		data_[size_] = std::move(value);
		++size_;
	}

	void clear() noexcept
	{
		for (size_t i = 0; i < size_; ++i)
		{
			data_[i] = T{};
		}
		size_ = 0;
	}

	void push_back(const T& value)
	{
		T copy = value;
		push_back(std::move(copy));
	}

	bool empty() const noexcept { return size_ == 0; }

	void pop_back()
	{
		if (size_ == 0)
		{
			throw std::out_of_range("Vector is empty");
		}
		--size_;
		data_[size_] = T{};
	}

	friend bool operator==(const simple_vector& lhs, const simple_vector& rhs)
	{
		if (lhs.size_ != rhs.size_)
			return false;
		for (size_t i = 0; i < lhs.size_; ++i)
		{
			if (!(lhs.data_.get()[i] == rhs.data_.get()[i]))
				return false;
		}
		return true;
	}

	friend bool operator!=(const simple_vector& lhs, const simple_vector& rhs)
	{
		return !(lhs == rhs);
	}

	friend auto operator<=>(const simple_vector& lhs, const simple_vector& rhs)
	{
		size_t min_size = (lhs.size_ < rhs.size_) ? lhs.size_ : rhs.size_;
		for (size_t i = 0; i < min_size; ++i)
		{
			if (lhs.data_.get()[i] < rhs.data_.get()[i])
				return -1;
			if (rhs.data_.get()[i] < lhs.data_.get()[i])
				return 1;
		}
		if (lhs.size_ < rhs.size_)
			return -1;
		if (lhs.size_ > rhs.size_)
			return 1;
		return 0;
	}

	friend std::ostream& operator<<(std::ostream& os, const simple_vector& vec)
	{
		os << "[";
		for (size_t i = 0; i < vec.size_; ++i)
		{
			os << vec.data_.get()[i];
			if (i != vec.size_ - 1)
				os << ", ";
		}
		os << "]";
		return os;
	}

	iterator erase(iterator where)
	{
		size_t index = where - begin();
		if (size_ == 0)
		{
			throw std::out_of_range("Vector is empty");
		}
		if (index >= size_)
		{
			index = size_ - 1;
		}
		for (size_t i = index; i < size_ - 1; ++i)
		{
			data_.get()[i] = std::move(data_.get()[i + 1]);
		}
		--size_;

		return begin() + index;
	}

   private:
	static bool alphabet_compare(const simple_vector<T>& lhs,
								 const simple_vector<T>& rhs)
	{
		return (lhs <=> rhs) < 0;
	}

	array_ptr<T> data_;
	size_t size_ = 0;
	size_t capacity_ = 0;
};
}  // namespace bmstu