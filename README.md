# push_swap

*This project has been created as part of the 42 curriculum by <eskomo>.*

# Push_swap
## **Description**
	The 'Push_swap' project is about creating a program with the goal to sort a stack of integers using the fewest possible operations.
	To achieve that, we need to use a sorting algorithm.
	The challenge is to only use a limited set of instructions (e.g., 'sa', 'pb', 'ra',...) to sort the stack in ascending order.
	The program takes a list of integers as arguments and prints the steps needed to sort them.

	We have two stacks, 'a' and 'b'.
		- Stack 'a' starts with all the input numbers.
		- Stack 'b' is empty.
	After the execution of the program: stack 'a' should be sorted in ascending order, (stack 'b' is for help), and print the taken sequence of operations, which should be the shortest.
	This project helps improve understanding of algorithms, complexity, and sorting techniques.

## **Instruction**
### Compilation
	To compile the project, run in Terminal:
		```bash
		make
	This will generate the `push_swap` executable program.
### Usage
	```bash
	./push_swap < List of integers >

	**Example**
	./push_swap 5 3 7

	**Output**
	sa
### Error
	- any input is not an integer
	- numbers are duplicated
	- numbers are out of integer range (INT_MIN > nbr > INT_MAX)
	- Then the program will display and exit:
		`Error`
	Btw. the code can handle both input ways: ./push_swap 5 3 7 or ./push_swap "5 3 7"
### Checker
	- Intranet ther is a 'checker' program that checks if the output is correct:
	```bash
	ARG="4 67 3 87 23"
	./push_swap $ARG | ./checker_linux $ARG
If the sorting is correct, it will show 'OK', otherwise 'KO'.
## Resources
	[Overview about Project](https://42-cursus.gitbook.io/guide/2-rank-02/push_swap)
	[About the used Algorithm](https://medium.com/@ayogun/push-swap-c1f5d2d41e97)
	[as well](https://github.com/suspectedoceano/push_swap/tree/main)
	[afs](https://www.youtube.com/watch?v=OaG81sDEpVk)
