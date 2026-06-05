#include <cstddef>
#include <iterator>
#include <ostream>

#include "/home/luu/Desktop/bmstu_cpp_course/tasks/bmstu_abstract_iterator/task_abstract_iterator/abstract_iterator.h"

namespace bmstu
{

template <typename T>
class list
{
	struct node
	{
		node() = default;

		node(node* prev, const T& value, node* next)
			: next_node_(next), prev_node_(prev), value_(value)
		{
		}

		T value_;
		node* next_node_ = nullptr;
		node* prev_node_ = nullptr;
	};

   public:
	struct iterator
		: public abstract_iterator<iterator, T, std::bidirectional_iterator_tag>
	{
		node* current = nullptr;

		iterator() = default;

		iterator(node* node_ptr) : current(node_ptr) {}

		iterator& operator++() override
		{
			if (current != nullptr)
			{
				current = current->next_node_;
			}

			return *this;
		}

		iterator& operator--() override
		{
			if (current != nullptr)
			{
				current = current->prev_node_;
			}

			return *this;
		}

		iterator operator++(int) override
		{
			iterator temp = *this;
			++(*this);
			return temp;
		}

		iterator operator--(int) override
		{
			iterator temp = *this;
			--(*this);
			return temp;
		}

		iterator& operator+=(
			const typename abstract_iterator<
				iterator,
				T,
				std::bidirectional_iterator_tag>::difference_type& n) override
		{
			for (std::ptrdiff_t i = 0; i < n; ++i)
			{
				++(*this);
			}

			return *this;
		}

		iterator& operator-=(
			const typename abstract_iterator<
				iterator,
				T,
				std::bidirectional_iterator_tag>::difference_type& n) override
		{
			for (std::ptrdiff_t i = 0; i < n; ++i)
			{
				--(*this);
			}

			return *this;
		}

		iterator operator+(const typename abstract_iterator<
						   iterator,
						   T,
						   std::bidirectional_iterator_tag>::difference_type& n)
			const override
		{
			iterator temp = *this;
			temp += n;
			return temp;
		}

		iterator operator-(const typename abstract_iterator<
						   iterator,
						   T,
						   std::bidirectional_iterator_tag>::difference_type& n)
			const override
		{
			iterator temp = *this;
			temp -= n;
			return temp;
		}

		typename abstract_iterator<iterator,
								   T,
								   std::bidirectional_iterator_tag>::reference
		operator*() const override
		{
			return current->value_;
		}

		typename abstract_iterator<iterator,
								   T,
								   std::bidirectional_iterator_tag>::pointer
		operator->() const override
		{
			return &(current->value_);
		}

		bool operator==(const iterator& other) const override
		{
			return current == other.current;
		}

		bool operator!=(const iterator& other) const override
		{
			return current != other.current;
		}

		explicit operator bool() const override { return current != nullptr; }

		typename abstract_iterator<
			iterator,
			T,
			std::bidirectional_iterator_tag>::difference_type
		operator-(const iterator& other) const override
		{
			typename abstract_iterator<
				iterator, T, std::bidirectional_iterator_tag>::difference_type
				count = 0;

			iterator it = other;

			while (it != *this)
			{
				++it;
				++count;
			}

			return count;
		}
	};

	using const_iterator = iterator;

	list()
	{
		head_ = new node();
		tail_ = new node();

		head_->next_node_ = tail_;
		tail_->prev_node_ = head_;

		size_ = 0;
	}

	template <typename It>
	list(It begin, It end) : list()
	{
		for (auto it_pos = begin; it_pos != end; ++it_pos)
		{
			push_back(*it_pos);
		}
	}

	list(std::initializer_list<T> values) : list()
	{
		for (const auto& value : values)
		{
			push_back(value);
		}
	}

	list(const list& other) : list()
	{
		for (const auto& value : other)
		{
			push_back(value);
		}
	}

	list(list&& other) : list() { swap(other); }

	~list()
	{
		clear();

		delete head_;
		delete tail_;
	}

	template <typename Type>
	void push_back(const Type& value)
	{
		insert(end(), value);
	}

	template <typename Type>
	void push_front(const Type& value)
	{
		insert(begin(), value);
	}

	bool empty() const noexcept { return size_ == 0u; }

	void clear()
	{
		node* current = head_->next_node_;

		while (current != tail_)
		{
			node* temp = current;
			current = current->next_node_;

			delete temp;
		}

		head_->next_node_ = tail_;
		tail_->prev_node_ = head_;

		size_ = 0;
	}

	size_t size() const { return size_; }

	void swap(list& other) noexcept
	{
		std::swap(head_, other.head_);
		std::swap(tail_, other.tail_);
		std::swap(size_, other.size_);
	}

	friend void swap(list& l, list& r) { l.swap(r); }

	iterator begin() noexcept { return iterator{head_->next_node_}; }

	iterator end() noexcept { return iterator{tail_}; }

	const_iterator begin() const noexcept
	{
		return const_iterator{head_->next_node_};
	}

	const_iterator end() const noexcept { return const_iterator{tail_}; }

	const_iterator cbegin() const noexcept
	{
		return const_iterator{head_->next_node_};
	}

	const_iterator cend() const noexcept { return const_iterator{tail_}; }

	T& operator[](size_t pos)
	{
		iterator it = begin();

		for (size_t i = 0; i < pos; ++i)
		{
			++it;
		}

		return *it;
	}

	const T& operator[](size_t pos) const
	{
		const_iterator it = begin();

		for (size_t i = 0; i < pos; ++i)
		{
			++it;
		}

		return *it;
	}

	iterator insert(const_iterator pos, const T& value)
	{
		node* current_node = pos.current;
		node* prev_node = current_node->prev_node_;

		node* new_node = new node(prev_node, value, current_node);

		prev_node->next_node_ = new_node;
		current_node->prev_node_ = new_node;

		++size_;

		return iterator{new_node};
	}

	friend bool operator==(const list& l, const list& r)
	{
		if (l.size() != r.size())
		{
			return false;
		}

		auto lit = l.begin();
		auto rit = r.begin();

		while (lit != l.end())
		{
			if (*lit != *rit)
			{
				return false;
			}

			++lit;
			++rit;
		}

		return true;
	}

	friend bool operator!=(const list& l, const list& r) { return !(l == r); }

	friend auto operator<=>(const list& lhs, const list& rhs)
	{
		auto lit = lhs.begin();
		auto rit = rhs.begin();

		while (lit != lhs.end() && rit != rhs.end())
		{
			if (*lit < *rit)
			{
				return std::strong_ordering::less;
			}

			if (*lit > *rit)
			{
				return std::strong_ordering::greater;
			}

			++lit;
			++rit;
		}

		if (lhs.size() < rhs.size())
		{
			return std::strong_ordering::less;
		}

		if (lhs.size() > rhs.size())
		{
			return std::strong_ordering::greater;
		}

		return std::strong_ordering::equal;
	}

	friend std::ostream& operator<<(std::ostream& os, const list& other)
	{
		os << "{";

		for (auto it = other.begin(); it != other.end(); ++it)
		{
			if (it != other.begin())
			{
				os << ", ";
			}

			os << *it;
		}

		os << "}";

		return os;
	}
	list& concat(list& other) noexcept
	{
		node* last_this = tail_->prev_node_;
		node* first_other = other.head_->next_node_;

		node* other_head = other.head_;
		node* this_tail = tail_;

		last_this->next_node_ = first_other;
		first_other->prev_node_ = last_this;

		this->tail_ = other.tail_;
		other.tail_ = this_tail;

		other.head_->next_node_ = this_tail;
		this_tail->prev_node_ = other.head_;

		size_ += other.size_;
		other.size_ = 0;

		return *this;
	}

   private:
	size_t size_ = 0;

	node* tail_ = nullptr;
	node* head_ = nullptr;
};

}  // namespace bmstu
