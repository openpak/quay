// Feed a synthetic multipart body on stdin. The listener must be on loopback.
#include "../src/Cafe/IOSU/nn/boss/raw_upload.h"
#include <iostream>
#include <iterator>
#include <vector>

int main()
{
	namespace upload = iosu::boss::upload;
	std::vector<unsigned char> data(std::istreambuf_iterator<char>{std::cin}, {});
	constexpr auto type = "multipart/form-data; boundary=fixture";
	if (upload::submit("https://example.invalid/", "Content-Type", type, data) ||
	    upload::submit(upload::endpoint, "Content-Type", "multipart/form-data; boundary=x\r\nX: bad", data) ||
	    upload::submit(upload::endpoint, "Host", type, data) ||
	    upload::submit(upload::endpoint, "Content-Type", type, {}))
		return 1;
	std::cout << upload::submit(upload::endpoint, "Content-Type", type, data) << '\n';
}
