#ifndef PMERGE_ME_HPP
#define PMERGE_ME_HPP

#include <deque>
#include <vector>
#include <string>
class PmergeMe
{
	
private:

	std::vector<std::vector<int> > _v;
	std::deque<std::deque<int> > _q;
	std::vector<int> _input;

public:
    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();
    void parse(int argc, char **argv);
    size_t getSize() const;
    double ft_vect();
    double ft_q();

};

#endif
