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
#include "dl_string.h"

namespace dl
{

template<typename T, std::size_t M, std::size_t N>
class Matrix
{
public:
	using Row = std::array<T, N>;//一行的长度为N列
	using Col = std::array<T, M>;//一列的长度为M行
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
	Matrix(const std::array<Row, M>& mul_fow)
	{
		for (size_t j = 0; j < N; ++j)
		{
			for (size_t i = 0; i < M; ++i)
			{
				_col[j][i] = mul_fow[i][j];
			}
		}
	}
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
			std::array<T, N> row{};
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
		log(fmt::format("{:=^32}", fmt::format("Matrix: {}x{}", M, N)));
		
		//所有元素
		std::array<std::array<std::string, N>, M> str_wh;
		for (size_t i = 0; i < M; ++i)
		{
			for (size_t j = 0; j < N; ++j)
			{
				str_wh[i][j] = fmt::format("{}", _col[j][i]);
			}
		}
		//合并为M行
		std::array<std::string, M> str_fow = dl::to_string(str_wh);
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
std::array<T, M> operator*(const Matrix<T, M, N>& a, const std::array<T, N>& v)
{
	std::array<T, M> ret{};
	for (size_t i = 0; i < M; ++i)
	{
		for (size_t j = 0; j < N; ++j)
			ret[i] += a[j][i] * v[j];
	}
	return ret;
}

namespace Mat
{
/**
* @brief 创建平移矩阵
*/
Matrix4 CreateIdentity()
{
	Matrix4 m;
	m.Identity();
	return m;
}

/**
* @brief 创建平移矩阵
*/
Matrix4 CreateTranslation(const Position3& t)
{
	Matrix4 m;
	m[0][0] = 1_f; m[1][0] = 0; m[2][0] = 0; m[3][0] = t[0];
	m[0][1] = 0; m[1][1] = 1_f; m[2][1] = 0; m[3][1] = t[1];
	m[0][2] = 0; m[1][2] = 0; m[2][2] = 1_f; m[3][2] = t[2];
	m[0][3] = 0; m[1][3] = 0; m[2][3] = 0; m[3][3] = 1_f;
	return m;
}

/**
* @brief 平移矩阵
*/
void ApplyTranslation(Matrix4& m, const Position3& t)
{
	m[3] = m[0] * t[0] + m[1] * t[1] + m[2] * t[2] + m[3];
}

/**
* @brief 创建旋转矩阵
*/
Matrix4 CreateRotation(const Position3& axis, Float angle)
{
	using namespace Math;
	Float a = angle;
	Float c = cos(a);
	Float s = sin(a);

	Position3 n = Normalize(axis);
	Position3 t = n * (1_f - c);

	Matrix4 m;
	m[0][0] = c + t[0] * n[0];
	m[0][1] = t[0] * n[1] + s * n[2];
	m[0][2] = t[0] * n[2] - s * n[1];
	m[0][3] = 0;

	m[1][0] = t[1] * n[0] - s * n[2];
	m[1][1] = c + t[1] * n[1];
	m[1][2] = t[1] * n[2] + s * n[0];
	m[1][3] = 0;

	m[2][0] = t[2] * n[0] + s * n[1];
	m[2][1] = t[2] * n[1] - s * n[0];
	m[2][2] = c + t[2] * n[2];
	m[2][3] = 0;

	m[3][0] = 0;
	m[3][1] = 0;
	m[3][2] = 0;
	m[3][3] = 1_f;
	return m;
}

/**
* @brief 创建旋转矩阵（四元数）
*/
Matrix4 CreateRotation(const Position4& q)
{
	Matrix4 m;
	Float q00 = q[0] * q[0];
	Float q11 = q[1] * q[1];
	Float q12 = q[1] * q[2];
	Float q03 = q[0] * q[3];
	Float q13 = q[1] * q[3];
	Float q02 = q[0] * q[2];
	Float q22 = q[2] * q[2];
	Float q23 = q[2] * q[3];
	Float q01 = q[0] * q[1];
	Float q33 = q[3] * q[3];
	m[0][0] = 2_f * (q00 + q11) - 1_f;
	m[1][0] = 2_f * (q12 - q03);
	m[2][0] = 2_f * (q13 + q02);
	m[3][0] = 0;
	m[0][1] = 2_f * (q12 + q03);
	m[1][1] = 2_f * (q00 + q22) - 1_f;
	m[2][1] = 2_f * (q23 - q01);
	m[3][1] = 0;
	m[0][2] = 2_f * (q13 - q02);
	m[1][2] = 2_f * (q23 + q01);
	m[2][2] = 2_f * (q00 + q33) -1; 
	m[3][2] = 0; m[0][3] = 0; m[1][3] = 0; m[2][3] = 0;
	m[3][3] = 1_f;
	return m;
}


/**
* @brief 创建缩放矩阵
*/
Matrix4 CreateScaling(const Position3& s)
{
	Matrix4 m;
	m[0][0] = s[0]; m[1][0] = 0; m[2][0] = 0; m[3][0] = 0;
	m[0][1] = 0; m[1][1] = s[1]; m[2][1] = 0; m[3][1] = 0;
	m[0][2] = 0; m[1][2] = 0; m[2][2] = s[2]; m[3][2] = 0;
	m[0][3] = 0; m[1][3] = 0; m[2][3] = 0; m[3][3] = 1_f;
	return m;
}

/**
* @brief 创建LookTo矩阵
*/
Matrix4 CreateLookTo(const Position3& eye, const Position3& dir, const Position3& up)
{
	using namespace Math;
	Position3 f = Normalize(dir);
	Position3 s = Normalize(CrossProduct(f, up));
	Position3 u = CrossProduct(s, f);

	Matrix4 m;
	m[0][0] = s[0]; m[1][0] = s[1]; m[2][0] = s[2]; m[3][0] = -DotProduct(s, eye);
	m[0][1] = u[0]; m[1][1] = u[1]; m[2][1] = u[2]; m[3][1] = -DotProduct(u, eye);
	m[0][2] = -f[0]; m[1][2] = -f[1]; m[2][2] = -f[2]; m[3][2] = DotProduct(f, eye);
	m[0][3] = 0; m[1][3] = 0; m[2][3] = 0; m[3][3] = 1_f;
	return m;
}

/**
* @brief 创建透视投影矩阵 [0, 1]
*/
Matrix4 CreatePerspective(Float fovy, Float aspect, Float z_near, Float z_far)
{
	assert(abs(aspect - std::numeric_limits<Float>::epsilon()) > 0);

	Float x = tan(fovy / 2_f);

	Matrix4 m;
	m[0][0] = 1_f / (aspect * x); m[1][0] = 0; m[2][0] = 0; m[3][0] = 0;
	m[0][1] = 0; m[1][1] = 1_f / x; m[2][1] = 0; m[3][1] = 0;
	m[0][2] = 0; m[1][2] = 0;
	m[2][2] = z_far / (z_near - z_far);
	m[3][2] = -(z_far * z_near) / (z_far - z_near);
	m[0][3] = 0; m[1][3] = 0; m[2][3] = -1_f; m[3][3] = 0;
	return m;
}
/**
* @brief 创建正交投影矩阵 [0, 1]
*/
Matrix4 CreateOrthogonal(Float left, Float top, Float right, Float bottom, Float z_near, Float z_far)
{
	Matrix4 m;
	m[0][0] = 2_f / (right - left); m[1][0] = 0;
	m[2][0] = 0; m[3][0] = -(right + left) / (right - left);

	m[0][1] = 0; m[1][1] = 2_f / (top - bottom);
	m[2][1] = 0; m[3][1] = -(top + bottom) / (top - bottom);

	m[0][2] = 0; m[1][2] = 0;
	m[2][2] = -1_f / (z_far - z_near);m[3][2] = -z_near / (z_far - z_near);

	m[0][3] = 0; m[1][3] = 0;m[2][3] = 0; m[3][3] = 1_f;
	return m;
}

/**
* @brief 获得逆矩阵
* @note 常见的方法有 求伴随矩阵、行列式值；还有LU分解法
* @note 这里暂时copy一下glm的代码
*/
Matrix4 GetInverse(const Matrix4& m)
{
	Float Coef00 = m[2][2] * m[3][3] - m[3][2] * m[2][3];
	Float Coef02 = m[1][2] * m[3][3] - m[3][2] * m[1][3];
	Float Coef03 = m[1][2] * m[2][3] - m[2][2] * m[1][3];

	Float Coef04 = m[2][1] * m[3][3] - m[3][1] * m[2][3];
	Float Coef06 = m[1][1] * m[3][3] - m[3][1] * m[1][3];
	Float Coef07 = m[1][1] * m[2][3] - m[2][1] * m[1][3];

	Float Coef08 = m[2][1] * m[3][2] - m[3][1] * m[2][2];
	Float Coef10 = m[1][1] * m[3][2] - m[3][1] * m[1][2];
	Float Coef11 = m[1][1] * m[2][2] - m[2][1] * m[1][2];

	Float Coef12 = m[2][0] * m[3][3] - m[3][0] * m[2][3];
	Float Coef14 = m[1][0] * m[3][3] - m[3][0] * m[1][3];
	Float Coef15 = m[1][0] * m[2][3] - m[2][0] * m[1][3];

	Float Coef16 = m[2][0] * m[3][2] - m[3][0] * m[2][2];
	Float Coef18 = m[1][0] * m[3][2] - m[3][0] * m[1][2];
	Float Coef19 = m[1][0] * m[2][2] - m[2][0] * m[1][2];

	Float Coef20 = m[2][0] * m[3][1] - m[3][0] * m[2][1];
	Float Coef22 = m[1][0] * m[3][1] - m[3][0] * m[1][1];
	Float Coef23 = m[1][0] * m[2][1] - m[2][0] * m[1][1];

	Position4 Fac0{ Coef00, Coef00, Coef02, Coef03 };
	Position4 Fac1{ Coef04, Coef04, Coef06, Coef07 };
	Position4 Fac2{ Coef08, Coef08, Coef10, Coef11 };
	Position4 Fac3{ Coef12, Coef12, Coef14, Coef15 };
	Position4 Fac4{ Coef16, Coef16, Coef18, Coef19 };
	Position4 Fac5{ Coef20, Coef20, Coef22, Coef23 };

	Position4 Vec0{ m[1][0], m[0][0], m[0][0], m[0][0] };
	Position4 Vec1{ m[1][1], m[0][1], m[0][1], m[0][1] };
	Position4 Vec2{ m[1][2], m[0][2], m[0][2], m[0][2] };
	Position4 Vec3{ m[1][3], m[0][3], m[0][3], m[0][3] };

	Position4 Inv0{ Vec1 * Fac0 - Vec2 * Fac1 + Vec3 * Fac2 };
	Position4 Inv1{ Vec0 * Fac0 - Vec2 * Fac3 + Vec3 * Fac4 };
	Position4 Inv2{ Vec0 * Fac1 - Vec1 * Fac3 + Vec3 * Fac5 };
	Position4 Inv3{ Vec0 * Fac2 - Vec1 * Fac4 + Vec2 * Fac5 };

	Position4 SignA{ +1, -1, +1, -1 };
	Position4 SignB{ -1, +1, -1, +1 };

	Matrix4 ret;
	ret[0] = Inv0 * SignA;
	ret[1] = Inv1 * SignB; 
	ret[2] = Inv2 * SignA;
	ret[3] = Inv3 * SignB;

	Position4 Row0{ ret[0][0], ret[1][0], ret[2][0], ret[3][0] };

	Position4 Dot0{ m[0] * Row0 };
	Float Dot1 = (Dot0[0] + Dot0[1]) + (Dot0[2] + Dot0[3]);

	Float OneOverDeterminant = (Float)1 / Dot1;
	ret *= OneOverDeterminant;
	return ret;
}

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

