/**
* @file		dl_matrix.h
* @brief	矩阵（列存储）
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-17
*
* @note		使用列优先存储（一列一列的内存分布，主要是可以直接传给glsl）
* @note		数学定义：m X n矩阵是由，m行、n列组成的矩阵，对应ij
* @note		右边矩阵先变换
*  - - - - n(j,x)
* |11 12 13 14
* |21 22 23 24
* |31 32 33 34
* |41 42 43 44
* m(i,y)
*/
#pragma once

#include <array>
#include "dl_type.h"
#include "dl_math.h"
#include "base/dl_string.h"

namespace dl
{
//! 矩阵
template<typename T, std::size_t M, std::size_t N>
class Matrix
{
public:
	using Row = Array<T, N>;//一行的长度为N列
	using Col = Array<T, M>;//一列的长度为M行
	static constexpr size_t MN = M * N;
	Matrix() {}

	/**
	* @brief 初始化
	* @note 如下所示
	* 	Matrix<int, 3, 2> mat({
	*		1, 2,
	*		3, 4,
	*		5, 6
	*	});
	*/
	Matrix(std::initializer_list<T> data)
	{
		size_t k = 0;
		for (auto iter : data)
		{
			size_t j = k / M;
			size_t i = k % M;
			_col[j][i] = iter;
			++k;
			if (k >= MN)
				return;
		}
	}
	/*Matrix(const Array<Row, M>& mul_fow)
	{
		for (size_t j = 0; j < N; ++j)
		{
			for (size_t i = 0; i < M; ++i)
			{
				_col[j][i] = mul_fow[i][j];
			}
		}
	}*/

	/**
	* @brief 传入地址构造，注意矩阵存储方式
	*/
	Matrix(const T* p)
	{
		for (size_t i = 0; i < MN; ++i)
			_d[i] = *(p + i);
	}

	/**
	* @brief 返回第j列
	*/
	Col& operator[](size_t j)
	{
		assert(j < N);
		return _col[j];
	}
	/**
	* @brief 返回第j列
	*/
	const Col& operator[](size_t j) const
	{
		assert(j < N);
		return _col[j];
	}

	/**
	* @brief 矩阵 加 矩阵
	* @note 对应值相加
	*/
	Matrix& operator+=(const Matrix& b)
	{
		for (size_t k = 0; k < MN; ++k)
			_d[k] += b._d[k];
	}
	/**
	* @brief 矩阵 乘 值
	* @note 满足交换律、分配律。为线性变换
	*/
	Matrix& operator*=(const T& v)
	{
		for (size_t k = 0; k < MN; ++k)
			_d[k] *= v;
		return *this;
	}
	
	/**
	* @brief 矩阵 乘 矩阵
	* @note this = this * b
	* @note 不满足交换律、消去律。满足分配律。不是线性变换
	* @note 由于返回自身，M与N必须相同
	*/
	Matrix& operator*=(const Matrix& b)
	{
		static_assert(M == N);
		for (size_t i = 0; i < M; ++i)
		{//计算一行后再覆盖（避免提前覆盖旧值）
			Array<T, N> row{};
			for (size_t j = 0; j < N; ++j)
			{
				for (size_t k = 0; k < N; ++k)
					row[j] += _col[k][i] * b[j][k];
			}
			for (size_t j = 0; j < N; ++j)
				_col[j][i] = row[j];
		}
		return *this;
	}
	/**
	* @brief 获得行列式的值，Determinant(A)
	* @note 需要递归余子式
	*/
//	Float GetDet()
//	{
//		static_dnd_assert(M == N);
//		if (M == 1)
//			return _d[0];
//		Float ret = 0;
//		//生成代数余子式 共M个，单个大小为M-1
//		Matrix<T, M - 1, N - 1> m;//假装它是行列式
//		for (size_t k = 0; k < M; ++k)
//		{//以第一列生成
//			for (size_t j = 0; j < M; ++j)
//				for (size_t j = 0; j < M; ++j)
//		}
//
////glm::inverse
//		return *this;
//	}
	/**
	* @brief 获得逆矩阵
	*/
	//Matrix GetInverse()
	//{
	//	//TODO
	//	static_dnd_assert(M == N);
	//	return *this;
	//}

	/**
	* @brief 设为单位矩阵
	*/
	void Identity()
	{
		static_assert(M == N);
		for (size_t j = 0; j < N; ++j)
		{
			for (size_t i = 0; i < M; ++i)
			{
				if (i == j)
					_col[j][i] = 1_f;
				else
					_col[j][i] = 0;
			}
		}
	}
	/**
	* @brief 转置（M不等于N时还需另外实现）
	*/
	void Transpose()
	{
		static_assert(M == N);
		for (size_t j = 0; j < N; ++j)
		{
			for (size_t i = 0; i < j; ++i)
			{
				swap(_col[j][i], _col[i][j]);
			}
		}
	}

	void Dump()
	{
		log_("{:=^32}", fmt::format("Matrix: {}x{}", M, N));
		
		//所有元素
		Array2<std::string, N, M> str_wh;
		for (size_t i = 0; i < M; ++i)
		{
			for (size_t j = 0; j < N; ++j)
			{
				str_wh[i][j] = fmt::format("{}", _col[j][i]);
			}
		}
		//合并为M行
		Array<std::string, M> str_fow = String::FormatString2(str_wh);
		for (size_t i = 0; i < M; ++i)
			log(str_fow[i]);

		std::string str = "Memory: ";
		for (size_t k = 0; k < MN; ++k)
		{
			str += fmt::format("{} ", _d[k]);
		}
		log(str);
	}

	const T& At(size_t i) const
	{
		return _d[i];
	}
	T& At(size_t i)
	{
		return _d[i];
	}
private:
	union
	{
		Col _col[N];//共N列
		T _d[MN];
	};
};

using Matrix4 = Matrix<Float, 4, 4>;


//! 判断相等
template<typename T, size_t M, size_t N>
bool operator==(const Matrix<T, M, N>& a, const Matrix<T, M, N>& b)
{
	for (size_t k = 0; k < Matrix<T, M, N>::MN; ++k)
	{
		if (a.At(k) != b.At(k))
			return false;
	}
	return true;
}

/**
* @brief 矩阵乘法
* @note 数学定义：A为m X p矩阵，B为p X n矩阵。得C = AB，其中C为m X n矩阵
*/
template<typename T, size_t M, size_t N, size_t P>
Matrix<T, M, N> operator*(const Matrix<T, M, P>& a, const Matrix<T, P, N>& b)
{
	Matrix<T, M, N> ret;
	for (size_t j = 0; j < N; ++j)
	{//按列写入
		for (size_t i = 0; i < M; ++i)
		{
			ret[j][i] = 0;
			for (size_t k = 0; k < P; ++k)
				ret[j][i] += a[k][i] * b[j][k];
		}
	}
	return ret;
}

/**
* @brief 矩阵 乘 向量
* @note 不满足交换律，将向量看为 n x 1的矩阵
* @note 返回的还是列向量
*/
template<typename T, size_t M, size_t N>
Array<T, M> operator*(const Matrix<T, M, N>& a, const Array<T, N>& v)
{
	Array<T, M> ret{};
	for (size_t i = 0; i < M; ++i)
	{
		for (size_t j = 0; j < N; ++j)
			ret[i] += a[j][i] * v[j];
	}
	return ret;
}
//! 矩阵操作
namespace Mat
{
/**
* @brief 创建单位矩阵
*/
inline Matrix4 CreateIdentity()
{
	Matrix4 m;
	m.Identity();
	return m;
}

/**
* @brief 创建平移矩阵
*/
Matrix4 CreateTranslation(const Position3& t);

/**
* @brief 平移矩阵
*/
void ApplyTranslation(Matrix4& m, const Position3& t);

/**
* @brief 创建旋转矩阵
*/
Matrix4 CreateRotation(const Position3& axis, Float angle);

/**
* @brief 创建旋转矩阵（四元数）
*/
Matrix4 CreateRotation(const Position4& q);


/**
* @brief 创建缩放矩阵
*/
Matrix4 CreateScaling(const Position3& s);

/**
* @brief 创建LookTo矩阵
*/
Matrix4 CreateLookTo(const Position3& eye, const Position3& dir, const Position3& up);

/**
* @brief 创建透视投影矩阵 [0, 1]
*/
Matrix4 CreatePerspective(Float fovy, Float aspect, Float z_near, Float z_far);
/**
* @brief 创建正交投影矩阵 [0, 1]
*/
Matrix4 CreateOrthogonal(Float left, Float top, Float right, Float bottom, Float z_near, Float z_far);

/**
* @brief 获得逆矩阵
* @note 常见的方法有 求伴随矩阵、行列式值；还有LU分解法
* @note 这里暂时copy一下glm的代码
*/
Matrix4 GetInverse(const Matrix4& m);

/**
* @brief 验证正确性
*/
void Test();

}


}

//复制使用

//Matrix4 m;
//m[0][0] = 1; m[1][0] = 0; m[2][0] = 0; m[3][0] = t[0];
//m[0][1] = 0; m[1][1] = 1; m[2][1] = 0; m[3][1] = t[1];
//m[0][2] = 0; m[1][2] = 0; m[2][2] = 1; m[3][2] = t[2];
//m[0][3] = 0; m[1][3] = 0; m[2][3] = 0; m[3][3] = 1;

