#include <print>
#include <fstream>
#include <vector>
#include <filesystem>

bool tryInstructions(const std::string& barcode, const unsigned len)
{
	if (len == 0) {return false;}

	// TODO:
	// Since we're constantly allocating and de-allocating, it would be slightly 
	// more efficient to allocate a container of max_size=barcode.length in the 
	// calling function.

	std::string instructions (len, '?');


	for (size_t i=0; i<barcode.length(); i++)
	{
		const char colour = barcode.at(i);
		if (colour == '?') {continue;}
		
		char instruction = instructions.at(i%len);		
		if (instruction == '?')
		{
			instructions.at(i%len) = colour;
			continue;
		}
		else if (instruction == colour) {continue;}
		else {
			return false;
		}
	}
	return true;
}

int calculateMinInstructions(const std::string& barcode)
{
	for(size_t i=1; i<=barcode.length(); i++)
	{
		if (tryInstructions(barcode, i)) {return i;}
	}
	return -1;
}

using Example_Type = std::pair<const std::string, unsigned>;
int main(void)
{
	std::filesystem::path input {"input/day04.txt"};

	Example_Type eg1 {"rgbrgbrgbr", 3};
	Example_Type eg2 {"?rv", 2};
	Example_Type eg3 {"o??v???y", 5};
	Example_Type eg4 {"??bg?v??", 4};
	Example_Type eg5 {"??b?????", 1};
	Example_Type eg6 {"???", 1};
	Example_Type eg7 {
		"rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r", 16
	};

	for (const auto& [barcode, expected] : {eg1,eg2,eg3,eg4,eg5,eg6,eg7})
	{
		std::println("'{}': {} (expected {})", barcode, calculateMinInstructions(barcode), expected);	
	}

	std::println();

	std::ifstream ifstream {input};
	
	unsigned total = 0;
	std::string concatenated {};
	std::string line{};
	while (std::getline(ifstream, line))
	{
		concatenated.append(line);
		auto res = calculateMinInstructions(line);
		if (res > 0)
		{
			total += res;
		}
		else
		{
			std::println("ERROR: '{}'", line);
		}
	}
	std::println("Part 1: {}", total);
	std::print("Part 2: ");
	std::println("{}", calculateMinInstructions(concatenated));
}
