#ifndef NEWTON_SOLVER_H
#define NEWTON_SOLVER_H

#include <cmath>

template <class T>
class NewtonSolver
{
public:
	T (*m_f)(T x);
	T (*m_fprime)(T x);
	const T m_precision;
	
	NewtonSolver(T (*f)(T), T (*fprime)(T), T precision);
	
	T Solve(T x);	
};


template <class T>
NewtonSolver<T>::NewtonSolver(T (*f)(T), T (*fprime)(T), T precision) :
	m_f(f), m_fprime(fprime), m_precision(precision)
{
}

template <class T>
T NewtonSolver<T>::Solve(T x)
{
	T h = m_f(x) / m_fprime(x);
	while (std::abs(h) >= m_precision)
	{
		h = m_f(x) / m_fprime(x);
		x = x - h;
	}
	return x;
}

#endif
