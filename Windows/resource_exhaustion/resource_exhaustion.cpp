#include <Windows.h>

static void cpu_loop()
{
	volatile double x = 1.0;
	for (;;)
	{
		for (int i = 0; i < 1000000; ++i)
		{
			x = x * 1.0000001 + 0.5;
			if (x > 1e6)
			{
				x = 1.0;
			}
		}
		Sleep(1);
	}
}

static void spawn()
{
	char path[MAX_PATH];
	if (!GetModuleFileNameA(nullptr, path, MAX_PATH))
	{
		return;
	}

	STARTUPINFOA si = {};
	si.cb = sizeof(si);
	PROCESS_INFORMATION pi = {};

	if (CreateProcessA(path, (LPSTR)"\"rechecked\" /quiet", nullptr, nullptr,
		FALSE, 0, nullptr, nullptr, &si, &pi))
	{
		CloseHandle(pi.hThread);
		CloseHandle(pi.hProcess);	
	}
}

int main(int argc, char* argv[])
{
	for (;;)
	{
		spawn();
		LPVOID h = VirtualAlloc(nullptr, 512ULL << 20, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		if (h)
		{
			volatile char* p = (volatile char*)h;
			for (size_t i = 0; i < (512ULL << 20); i += 4096)
			{
				p[i] = (char)i;
			}
			static_cast<void>(h);
		}
		cpu_loop();
	}
}
