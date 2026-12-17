#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm> //  to get the copy fucntion
#include <iterator>
#include <utility> // std::pair

using namespace std;
int lastIndex = 0;
int main()
{
	std::vector<int> numbersX;
	std::vector<int> numbery;
	std::vector<std::pair<int, int>> numberPairs;
	numbersX.push_back(1);
	numbersX.push_back(2);
	numbersX.push_back(3);
	numbersX.push_back(4);
	numbersX.push_back(5);
	numbersX.push_back(6);

	numbery.push_back(1);
	numbery.push_back(2);
	numbery.push_back(3);
	numbery.push_back(4);
	numbery.push_back(5);
	numbery.push_back(6);

	lastIndex = numbersX.size() - 2;
	for (int i = 0; i <= lastIndex; i++)
	{
		numberPairs.push_back({numbersX[lastIndex - i], numbery[lastIndex - i]});
	}

	
	// for dispaly debug purposes
	cout << "[";
	for (size_t i = 0; i < numberPairs.size(); i++)
	{
		cout << "(" << numberPairs[i].first << ", " << numberPairs[i].second << ")";
		if (i + 1 < numberPairs.size())
		{
			cout << ", ";
		}
	}
	cout << "]" << endl;

	return 0;
}
