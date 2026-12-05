#include "MutantStack.hpp"
#include <iostream>
#include <list>
#include <algorithm>

int main()
{
	std::cout << "SUBJECT MAIN" << std::endl;
	MutantStack<int> mstack;

	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);

	std::cout << "\nLIST (must print the same)" << std::endl;
	std::list<int> mlist;

	mlist.push_back(5);
	mlist.push_back(17);
	std::cout << mlist.back() << std::endl;
	mlist.pop_back();
	std::cout << mlist.size() << std::endl;
	mlist.push_back(3);
	mlist.push_back(5);
	mlist.push_back(737);
	mlist.push_back(0);
	std::list<int>::iterator lit = mlist.begin();
	std::list<int>::iterator lite = mlist.end();
	++lit;
	--lit;
	while (lit != lite)
	{
		std::cout << *lit << std::endl;
		++lit;
	}

	std::cout << "\nEMPTY STACK" << std::endl;
	MutantStack<int> empty;
	if (empty.begin() == empty.end())
		std::cout << "begin == end" << std::endl;

	std::cout << "\nCOPY (changing the copy must not change the original)"
		<< std::endl;
	MutantStack<int> copy(mstack);
	*copy.begin() = 42;
	std::cout << "original first: " << *mstack.begin() << std::endl;
	std::cout << "copy first:     " << *copy.begin() << std::endl;

	std::cout << "\nASSIGNMENT" << std::endl;
	MutantStack<int> assigned;
	assigned.push(1);
	assigned = mstack;
	std::cout << "size: " << assigned.size() << ", top: " << assigned.top()
		<< std::endl;
	assigned.push(42);
	std::cout << "after assigned.push(42): assigned size "
		<< assigned.size() << ", original size " << mstack.size()
		<< std::endl;

	std::cout << "\nCONST ITERATOR" << std::endl;
	const MutantStack<int> &cref = mstack;
	MutantStack<int>::const_iterator cit;
	for (cit = cref.begin(); cit != cref.end(); ++cit)
		std::cout << *cit << " ";
	std::cout << std::endl;

	std::cout << "\nSTL ALGORITHMS" << std::endl;
	if (std::find(mstack.begin(), mstack.end(), 737) != mstack.end())
		std::cout << "737 found" << std::endl;
	std::sort(mstack.begin(), mstack.end());
	for (it = mstack.begin(); it != mstack.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	return 0;
}
