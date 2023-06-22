/**
* @file		dl_algorithm.h
* @brief	算法
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-22
*
* @note
*/
#pragma once


namespace dl
{
	/**
	* @brief 限制数值到 [0, 1]
	*/
	template<typename T>
	constexpr T saturate(const T& x)
	{
		return std::clamp<T>(x, 0, 1);
	}

	/**
	* @brief 是否数值在[0, 1]
	*/
	template<typename T>
	constexpr T is_saturate(const T& x)
	{
		return x >= 0 && x <= 1;
	}

	/**
	* @brief 向量叉乘
	*/
	template<typename T>
	constexpr array<T, 3> cross(const array<T, 3>& a, const array<T, 3>& b)
	{
		return {
			a[1] * b[2] - a[2] * b[1],
			a[2] * b[0] - a[0] * b[2],
			a[0] * b[1] - a[1] * b[0] };
	}


	//! 对容器任意元素的判断
	namespace Any
	{
		/**
		* @brief 判断容器任意元素等于某值
		* @param[in] container 操作的容器
		* @param[in] v 要比较的值
		*/
		template<typename C, typename V>
		bool Equal(const C& container, const V& v)
		{
			for (auto& iter : container)
			{
				if (iter == v)
					return true;
			}
			return false;
		}


		template<typename C>
		bool Zero(const C& container)
		{
			return Equal(container, 0);
		}

		/**
			* @brief 判断容器任意元素满足条件
			* @param[in] container 操作的容器
			* @param[in] func 条件
		*/
		template<typename C, typename F>
		bool Yes(const C& container, F func)
		{
			for (auto& iter : container)
			{
				if (func(iter))
					return true;
			}
			return false;
		}
	}

	//! 对容器每个元素单独的操作（多对多的关系）
	namespace Each
	{
		/**
		* @brief 取两者最小值为新元素
		* @note 类型长度一致，所以用array
		*/
		template<typename T, size_t N>
		array<T, N> Min(const array<T, N>& a, const array<T, N>& b)
		{
			array<T, N> ret;
			for (size_t i = 0; i < N; ++i)
			{
				ret[i] = std::min(a[i], b[i]);
			}
			return ret;
		}

		/**
		* @brief 限制元素到 前闭后开区间（过大自动减1）
		* @note 不能是浮点型
		*/
		template<IsInteger T, size_t N>
		array<T, N> Limit(const array<T, N>& a, const array<T, N>& b, const array<T, N>& c)
		{
			array<T, N> ret;
			for (size_t i = 0; i < N; ++i)
			{
				if (a[i] < b[i])
					ret[i] = b[i];
				else if (a[i] >= c[i])
					ret[i] = c[i] - 1;
				else
					ret[i] = a[i];
			}
			return ret;
		}

		/**
		* @brief 每个元素都小于返回真
		* @note 类型长度一致，所以用array
		*/
		template<typename T, size_t N>
		constexpr bool Less(const array<T, N>& a, const array<T, N>& b)
		{
			for (size_t i = 0; i < N; ++i)
			{
				if (!(a[i] < b[i]))
					return false;
			}
			return true;
		}
		/**
		* @brief 线性插值
		* @param[in] a 容器a
		* @param[in] b 容器b
		* @param[in] t 系数
		*/
		template<IsReal T, size_t N>
		array<T, N> Lerp(const array<T, N>& a, const array<T, N>& b, T t)
		{
			array<T, N> ret;
			for (size_t i = 0; i < N; ++i)
			{
				ret[i] = std::lerp(a[i], b[i], t);
			}
			return ret;
		}

		/**
		* @brief 传入2个容器，对每个元素进行线性插值
		* @param[in] a 容器a
		* @param[in] b 容器b
		* @param[in] t 系数
		* @param[in] func 对结果的操作（比如round)
		*/
		template<typename T, size_t N, IsReal R>
		array<T, N> Lerp(const array<T, N>& a, const array<T, N>& b, R t, R(*func)(R))
		{
			array<T, N> ret;
			for (size_t i = 0; i < N; ++i)
			{
				ret[i] = (T)func(std::lerp((R)a[i], (R)b[i], t));
			}
			return ret;
		}
	}
	//! 从容器选择1或N个元素
	namespace Pick
	{

		/**
		* @brief 返回容器最大值
		* @param[in] container 操作的容器
		* @retval 为空时，返回类型的最小值
		*/
		template<typename C>
		C::value_type Max(const C& container)
		{
			using V = C::value_type;
			V ret = std::numeric_limits<V>::min();
			for (auto& iter : container)
			{
				ret = max(ret, iter);
			}
			return ret;
		}


		/**
		* @brief 获取容器元素，如果小了，就扩容
		* @attention 对引用取地址，并非原本引用对象的地址
		* @attention resize可能导致重分配内存，但不会修改旧元素值
		*/
		template<typename T>
		T& CreateIfEmpty(vector<T>& vec, size_t n)
		{
			if (n >= vec.size())
				vec.resize(n + 1);
			return vec[n];
		}

		/**
		* @brief 获取容器元素，如果小了，就扩容
		*/
		template<typename T>
		T* CreateIfEmpty(vector<T>* vec, size_t n)
		{
			if (n >= vec->size())
				vec->resize(n + 1);
			return &(*vec)[n];
		}
		/**
		* @brief 获取容器元素，如果小了，就扩容
		*/
		template<typename T>
		T& CreateIfEmpty(vector<vector<T>>& vec, size_t n0, size_t n1)
		{
			if (n0 >= vec.size())
				vec.resize(n0 + 1);
			return CreateIfEmpty(vec[n0], n1);
		}


	}

	/**
		* @brief 动态类型强转
		* @note 记得传入指针进行多态
	*/
	template<typename T>
	[[deprecated]]
	inline T cast_dynamic(void* p)
	{
		return dynamic_cast<T>(p);
	}


	/**
	* @brief 限制到大于某个值，如果修改了原值则返回true
	*/
	template<typename T, size_t N>
	bool limit_bigger(array<T, N>& a, const array<T, N>& limit)
	{
		bool ret = false;
		for (int i = 0; i != N; ++i)
		{
			if (a[i] < limit[i])
			{
				a[i] = limit[i];
				ret = true;
			}
		}
		return ret;
	}


	//-------------------------------------------------------other-----------------------------------------

	/**
		* @brief 从容器container中移除 最后 匹配到的a元素 之前（包含a）的所有元素，如果没有匹配到，则什么都不做。
		* @param container 操作的容器
		* @param[in] a 要匹配的元素
		* @remarks {"data/image/cat.png", '/'} -> "cat.png"
	*/
	template<typename T, typename V>
	void erase_head_from_last(T& container, const V& a)
	{
		auto iter = find(container.rbegin(), container.rend(), a);

		if (iter != container.rend())
			container.erase(container.begin(), iter.base());
	}
	//! 移除算法
	namespace Erase
	{
		/**
		* @brief 从容器container中移除 最后 匹配到的a元素 之后（不包含a）的所有元素，如果没有匹配到，则什么都不做。
		* @param container 操作的容器
		* @param[in] a 要匹配的元素
		* @retval 成功移除返回true
		* @remarks {"data/image/cat.png", '.'} -> "data/image/cat."
		*/
		template<typename T, typename V>
		bool TailFromLast(T& container, const V& a)
		{
			auto iter = find(container.rbegin(), container.rend(), a);
			if (iter == container.rend())
				return false;
			container.erase(iter.base(), container.end());
			return true;
		}
		/**
		* @brief 从容器a中移除 存在于容器b的元素
		*/
		template<typename T>
		void Match(T& a, const T& b)
		{
			for (auto iter = a.begin(); iter != a.end();)
			{
				if (Any::Equal(b, *iter))
					a.erase(iter++);
				else
					++iter;
			}
		}
	}
	//! 填充算法
	namespace Fill
	{
		/**
		* @brief 容器container填0
		*/
		template<typename T>
		void Zero(T& container)
		{
			for (auto& iter : container)
				iter = 0;
		}

		/**
		* @brief 填充为同一值
		*/
		template<typename T, size_t N>
		array<T, N> All(const T& v)
		{
			array<T, N> ret;
			for (auto& iter : ret)
				iter = v;
			return v;
		}
	}



	/**
		* @brief 从容器container不断取出第一个元素，执行操作
		* @param container 操作的容器
		* @param[in] func 对元素执行的操作
		* @note 将容器置空可以中断执行
	*/
	template<PopFrontAble C, typename F>
	void operate_front(C& container, F func)
	{
		while (!container.empty())
		{
			auto iter = container.front();
			container.pop_front();

			func(iter);
		}
	}

	//! 类似子串的操作
	namespace Sub
	{
		/**
		* @brief 子串匹配
		* @param a 容器a
		* @param b 容器b
		* @retval b是a的子串，则返回true
		*/
		template<typename T>
		bool IsSub(const T& a, const T& b)
		{
			return search(a.begin(), a.end(), b.begin(), b.end()) != a.end();
		}

		/**
		* @brief 子串匹配
		* @retval b是a的子串，并且在头部，则返回true
		*/
		template<typename T>
		bool IsBegin(const T& a, const T& b)
		{
			auto iter_a = a.begin();
			auto iter_b = b.begin();
			while (iter_b != b.end())
			{
				if (iter_a == a.end())
					return false;
				if (*iter_b != *iter_a)
					return false;
				++iter_a;
				++iter_b;
			}
			return true;
		}
	}


	//! 查找算法
	namespace Find
	{
		/**
		* @brief find，返回下标
		* @note 失败返回-1
		*/
		template<typename T, typename V>
		size_t Index(const T& container, const V& v)
		{
			size_t size = container.size();
			for (size_t i = 0; i < size; ++i)
			{
				if (container[i] == v)
				{
					return i;
				}
			}
			return -1;
		}
		/**
		* @brief find，返回下标
		* @note 失败返回y == size
		*/
		template<typename T, typename V>
		array<size_t, 2> Index(const vector<vector<T>>& container, const V& v)
		{
			array<size_t, 2> ret{};
			for (; ret[1] < container.size(); ++ret[1])
			{
				auto& line = container[ret[1]];
				for (ret[0] = 0; ret[0] < line.size(); ++ret[0])
				{
					if (line[ret[0]] == v)
					{
						return ret;
					}
				}
			}
			return ret;
		}
	}

	//! 所有元素操作，返回一个值
	namespace Accumulate
	{
		//因为减 和 除是逆操作，其值互反，所以这儿不实现
		//标准库的accumulate需要传入初值，这里简化了

		//! 求和sum
		template<typename C>
		constexpr auto Add(const C& container)
		{
			using V = std::decay_t<decltype(container)>;
			using T = typename V::value_type;
			if (container.empty())\
				return T{};
			T ret = *container.begin();
			for (auto iter = container.begin() + 1; iter != container.end(); ++iter)
				ret += *iter;
			return ret;
		}

		//! 求积product
		template<typename C>
		constexpr auto Mul(const C& container)
		{
			using V = std::decay_t<decltype(container)>;
			using T = typename V::value_type;
			if (container.empty())\
				return T{};
			T ret = *container.begin();
			for (auto iter = container.begin() + 1; iter != container.end(); ++iter)
				ret *= *iter;
			return ret;
		}
	}


	/**
		* @brief 取地址，可用于右值
		* @note 注意对象生命周期
	*/
	template<typename T>
	inline T* pointer(T&& x)
	{
		return &x;
	}

	/**
		* @brief 加上const修饰
	*/
	template<typename T>
	inline const T& constant(T& v)
	{
		return v;
	}



	/**
		* @brief 替换容器元素值
	*/
	//template<typename T, typename V>
	//inline void replace(T& vec, V v, V v_new)
	//{
	//	for (auto& iter : vec)
	//	{
	//		if (iter == v)
	//			iter = v_new;
	//	}
	//}

	/**
		* @brief 返回 重复元素位置，没有返回end
	*/
	template<typename C>
	auto find_equal(C& container)
	{
		for (auto iter = container.begin(); iter != container.end(); ++iter)
		{
			auto iter1 = iter;
			++iter1;
			for (; iter1 < container.end(); ++iter1)
			{
				if (*iter == *iter1)
					return iter1;
			}
		}
		return container.end();
	}


	/**
		* @brief 隔n个元素就插入1个分割符，首尾不会出现分割符
		* @remarks { "1234567890", ',', 3} -> 123,456,789,0
	*/
	template<typename T, typename V>
	T insert_per_num(const T& container, V v, size_t per_num)
	{
		if (container.size() <= per_num)
			return T(container);

		size_t num = (container.size() - 1) / per_num;//每3个插入计算得出：9 -> 2; 11 -> 3
		T ret;
		ret.resize(num + container.size());

		size_t i = 0;
		auto iter = container.begin();
		auto iter_ret = ret.begin();
		while (iter != container.end())
		{
			*iter_ret++ = *iter++;
			++i;
			//满per_num额外加入一个v，且不为最后一个
			if (i % per_num == 0
				&& i < container.size())
				*iter_ret++ = v;
		}

		return ret;
	}

	/**
		* @brief 从后面往前，隔n个元素就插入1个值，首尾不会出现分割符
		* @remarks { "123456789", ',', 3} -> 123,456,789
	*/
	template<typename T, typename V>
	T r_insert_per_num(const T& container, V v, size_t per_num)
	{
		if (container.size() <= per_num)
			return T(container);

		size_t num = (container.size() - 1) / per_num;//每3个插入计算得出：9 -> 2; 11 -> 3
		T ret;
		ret.resize(num + container.size());

		size_t i = 0;
		auto iter = container.rbegin();
		auto iter_ret = ret.rbegin();
		while (iter != container.rend())
		{
			*iter_ret++ = *iter++;
			++i;
			//满per_num额外加入一个v，且不为最后一个
			if (i % per_num == 0
				&& i < container.size())
				*iter_ret++ = v;
		}

		return ret;
	}

	/**
	* @brief 以 元素 分割 容器
	* @param[in] container 容器
	* @param[in] delimiter 分割符
	* @param[out] ret 返回分割之后的
	*
	* @note 返回数量必定为分割符数量+1
	*
	* @remarks {1,2,2,5,} -> {1 2 2 5 0}
	* @remarks {,1,2,2,5} -> {0 1 2 2 5}
	* @remarks {,,1,,,2,2,5} -> {0 0 1 0 0 2 2 5}
	*/
	template<typename T, typename V>
	void split(const T& container, V delimiter, vector<T>& ret)
	{
		if (container.empty())return;

		//主迭代器位置
		auto iter_begin = container.begin();

		while (true)
		{
			//当前位置就是分隔符，则添加 空元素
			if (*iter_begin == delimiter)
			{
				ret.push_back(T());
				if (++iter_begin == container.end())
				{
					ret.push_back(T());//还要额外添加一个
					return;
				}
			}
			else
			{
				//分隔符位置
				auto iter_find = find(iter_begin, container.end(), delimiter);

				if (iter_find == container.end())
				{//分隔符 未找到（说明字符串读完了，最后没有分隔符的情况）
					ret.emplace_back(T(iter_begin, container.end()));
					return;
				}
				else
				{
					ret.emplace_back(T(iter_begin, iter_find));
					iter_begin = iter_find + 1;
				}
			}
		}
	}

	/**
	* @brief 以 元素 分割 容器
	* @param[in] container 容器
	* @param[in] delimiter 分割符
	* @param[out] ret 返回分割之后的
	*
	* @note 不会构造空元素
	*
	* @remarks {1,2,2,5,} -> {1 2 2 5}
	* @remarks {,1,2,2,5} -> {1 2 2 5}
	* @remarks {,,1,,,2,2,5} -> {1 2 2 5}
	*/
	template<typename T, typename V>
	void split_no_empty(const T& container, V delimiter, vector<T>& ret)
	{
		if (container.empty())return;

		//主迭代器位置
		auto iter_begin = container.begin();

		while (true)
		{
			//当前位置就是分隔符，不添加 空元素，只往后移动
			if (*iter_begin == delimiter)
			{
				if (++iter_begin == container.end())
					return;
			}
			else
			{
				//分隔符位置
				auto iter_find = find(iter_begin, container.end(), delimiter);

				if (iter_find == container.end())
				{//分隔符 未找到（说明字符串读完了，最后没有分隔符的情况）
					ret.emplace_back(T(iter_begin, container.end()));
					return;
				}
				else
				{
					ret.emplace_back(T(iter_begin, iter_find));
					iter_begin = iter_find + 1;
				}
			}
		}
	}

	/**
	* @brief 以 子串 分割 容器
	* @param[in] container 容器
	* @param[in] delimiter 分割符
	* @param[out] ret 返回分割之后的
	*
	*
	* @remarks "xxABCxxABCxxABC"，xx" ->  {"", "ABC", "ABC", "ABC"}
	*/
	template<typename T>
	void split_sub(const T& container, const T& delimiter, vector<T>& ret)
	{
		dnd_assert(!delimiter.empty());

		auto iter_pre = container.begin();
		auto iter_d = delimiter.begin();

		bool mode_d = false;//是否匹配分隔符中
		auto iter_cur = iter_pre;

		auto iter_cat = iter_pre;//开始匹配分隔符的位置

		while (true)
		{
			if (!mode_d)
			{//正常模式
				if (*iter_cur == *iter_d)
				{//匹配到分隔符首个，进入匹配模式
					mode_d = true;
					iter_cat = iter_cur;
					++iter_cur;
					++iter_d;
					continue;
				}
				else
				{
					++iter_cur;
					if (iter_cur == container.end())
					{
						ret.push_back(T(iter_pre, iter_cur));
						return;
					}
				}
			}
			else
			{//匹配模式
				if (iter_d == delimiter.end())
				{//完全匹配分隔符
					ret.push_back(T(iter_pre, iter_cat));
					mode_d = false;
					iter_d = delimiter.begin();
					iter_pre = iter_cur;
					continue;
				}

				if (iter_cur == container.end())
				{//字符结束，未完全匹配
					ret.push_back(T(iter_pre, iter_cur));
					return;
				}

				if (*iter_cur == *iter_d)
				{//当前匹配
					++iter_cur;
					++iter_d;
					continue;
				}
				else
				{//不匹配，进入普通模式
					mode_d = false;
					iter_d = delimiter.begin();
					continue;
				}
			}
		}
	}

	/**
	* @brief 成对遍历
	* @param[in] container 容器
	* @param[in] func 操作函数
	* @param[in] ring 为真时，末尾元素 与 首元素成对再操作一次
	*
	* @note ring为真时，1个元素操作{0, 0}，2个元素操作{0, 1}, {1, 0}
	*/
	template<typename C, typename F>
	void for_couple(const C& container, F func, bool ring = false)
	{
		if (container.empty())
		{
			return;
		}

		auto iter_pre = begin(container);
		auto iter_cur = iter_pre + 1;

		for (; iter_cur != end(container);)
		{
			func(*iter_pre, *iter_cur);
			++iter_pre;
			++iter_cur;
		}
		if (ring)
			func(*iter_pre, *begin(container));
	}

	/**
	* @brief 遍历树（使用栈，深度优先）
	* @param[in] root 根节点
	* @param[in] func_child 获取子节点函数
	* @param[in] func 操作节点函数
	*
	* @note 注意T为指针类型。可以尝试使用NTree类
	*/
	template<IsPointer T, typename FC, typename F>
	void for_tree(T root, FC func_child, F func)
	{
		stack<T> s;
		s.push(root);

		while (!s.empty())
		{
			T node_this = s.top();
			s.pop();
			func(node_this);

			//反向添加，这样左子树先遍历
			using C = decltype(func_child(node_this));
			C c = func_child(node_this);
			for (auto iter = c->rbegin(); iter != c->rend(); ++iter)
			{
				T& node = *iter;
				s.push(node);
			}
		}
	}

	/**
	* @brief RAII清理操作
	*/
	template<typename F>
	class finally
	{
	public:
		finally(F && func) : _func(func) {}
		~finally() { _func(); }
	private:
		F _func;
	};

	/**
		* @brief 返回静态数组长度
		* @note 使用std::size，类似C::a时才需使用自己
	*/
	/*template<typename T, size_t N>
	[[deprecated]]
	constexpr size_t arr_size(const T(&)[N])
	{
		return N;
	}*/


	/**
		* @brief 返回数组最后一个元素
	*/
	template<typename T, size_t N>
	constexpr T& arr_last(const T(&arr)[N])
	{
		return arr[N - 1];
	}

	/**
		* @brief 返回符号，正数返回1、负数返回-1、0返回0
	*/
	template<IsSigned T>
	constexpr T sign(const T& v)
	{
		if (v > 0)
			return 1;
		else if (v < 0)
			return -1;
		else
			return 0;
	}

	/**
		* @brief 对角线距离（注意不是真的对角线，而是取宽高较大者）
	*/
	/*template<typename T, size_t N>
	constexpr T diagonal_distance(const array<T, N>& p0, const array<T, N>& p1)
	{
		array<T, N> dt = p1 - p0;
		Every::Abs(dt);
		return Pick::Max(dt);
	}*/
	template<typename C>
	constexpr C::value_type diagonal_distance(const C& p0, const C& p1)
	{
		C dt = p1 - p0;
		Every::Abs(dt);
		return Pick::Max(dt);
	}

	/**
	* @brief 固定条件的字符串，生成唯一id
	* @param[in] str 字符数组
	*
	* @note 最多10个字符，可包含 字母、数字、下划线、点
	* @note 与base64一致，下划线替换+，点替换/
	*/
	template<size_t N>
	consteval uint64_t str_uid(const char(&str)[N])
	{
		//64 / 6 = 10 再加1结束符
		static_assert(N > 0 && N <= 11, "字符串长度过长！");
		uint64_t ret = 0;
		for (size_t i = 0; i < N - 1; ++i)
		{
			char ch = str[i];

			if (ch >= 48 && ch <= 57)
				ch += 6;//0-9
			else if (ch >= 65 && ch <= 90)
				ch -= 65;//A-Z
			else if (ch >= 97 && ch <= 122)
				ch -= 71;//a-z
			else if (ch == 95)
				ch = 62;
			else if (ch == 46)
				ch = 63;
			else
				dnd_assert(0 && "只能是字母、数字、下划线、点！");

			ret |= ((uint64_t)ch << (i * 6));
		}
		return ret;
	}

}
