#include <thread>
#include <filesystem>
#include <string>
#include <vector>
#include <fstream>

namespace fs = std::filesystem;
fs::path outDir = "./LOL/";



void func(std::string sw)
{
	for (long long i = 0 ;; ++i)
	{
		std::string name = sw + std::to_string(i); 
		std::ofstream file(outDir / name);
		if(!file.is_open())
		{
			return;
		}
		else
		{
      std::string txt;
      for (int j = 0; j < 11111; ++j)
      {
          txt += "A Long String";
      }
			file << txt;
		}
	}
}

int main()
{
	fs::create_directories(outDir);
	std::vector<std::thread> threads;
	
	for (int i = 0 ; i < 155; ++i)
	{
		threads.emplace_back(func,"Thread" + std::to_string(i) + "_");
	}

	for (auto& t : threads)
	{
		t.join();
	}

	return 127;
}
