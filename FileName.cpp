#include <iostream>

#include <string>
#include <map>
#include <vector>

//this is 0~9 only token library. but cross change ok. so nothing fixed griphed.

template<class R, class A>
R _Mk(A&& arg)
{
	return R(std::to_string(arg));
}

template<class R, class T,class... Args>
R _Mk(const T& A,Args&&... args)
{
	//R r = A+_Mk<R,T>(Arg...);
	R r = std::to_string(A) + _Mk<R,T>( static_cast<T>(args)... );
	return r;
}

template<class R,class T, class... Args>
R Make(Args&&... args)
{
	return _Mk<R,T>(args...);
}

template<class R, class T>
std::vector<R> Sep(const T& arg ,auto F)
{	
	std::vector<R> V;
	R X = R();
	for (auto& o: arg) {
		X += o;
		if (!F(o)) {
			V.push_back(X);
			X = R();
		}
	}
		
	return V;
}

int main()
{
	std::string s = Make<std::string, int, char, double>(1, 'a', 3.14);
	std::cout << s << std::endl;

	std::vector<int> v = { 1,2,3,4,5,6 };
	auto v2 = Sep<int>(v, [](int i) { return i % 2 == 0; });
	for (auto& o : v2) {
		std::cout << o << std::endl;
	}
}