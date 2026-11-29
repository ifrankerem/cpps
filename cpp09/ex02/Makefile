CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -pedantic -g
INFILES = main.cpp PmergeMe.cpp
HEADERS = PmergeMe.hpp
OBJFILES = $(INFILES:.cpp=.o)

NAME = PmergeMe

all: $(NAME)

$(NAME): $(OBJFILES)
	$(CXX) $(CXXFLAGS) $(OBJFILES) -o $(NAME)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJFILES)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	@bash tests.sh

.PHONY: all clean fclean re test
