#pragma once

#include <charconv>
#include <cstdlib>
#include <span>
#include <string>
#include <string_view>
#include <curl/curl.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

namespace iosu::boss::upload
{
	inline constexpr size_t limit = 1024 * 1024;
	inline constexpr std::string_view endpoint = "https://wup-agmj.app.nintendo.net/post";

	inline std::string hex(std::span<const unsigned char> bytes)
	{
		constexpr char digits[] = "0123456789abcdef";
		std::string result;
		for (auto b : bytes)
		{
			result += digits[b >> 4];
			result += digits[b & 15];
		}
		return result;
	}

	// Development transport only. Neither the destination nor arbitrary headers come from the guest.
	inline long submit(std::string_view url, std::string_view key, std::string_view value,
	                   std::span<const unsigned char> body)
	{
		const char* setting = std::getenv("QUAY_JUDD_LOOPBACK_PORT");
		if (!setting || url != endpoint || key != "Content-Type" ||
		    !value.starts_with("multipart/form-data; boundary=") || value.size() > 511 ||
		    value.find_first_of("\r\n") != std::string_view::npos || body.empty() || body.size() > limit)
			return 0;
		std::string_view port(setting);
		unsigned short number = 0;
		auto parsed = std::from_chars(setting, setting + port.size(), number);
		if (parsed.ec != std::errc{} || parsed.ptr != setting + port.size() || number < 1024)
			return 0;

		unsigned char digest[20], id[16];
		if (!EVP_Digest(body.data(), body.size(), digest, nullptr, EVP_sha1(), nullptr) ||
		    RAND_bytes(id, sizeof(id)) != 1)
			return 0;
		auto* curl = curl_easy_init();
		if (!curl)
			return 0;
		curl_slist* headers = nullptr;
		for (auto& header : {std::string("Host: wup-agmj.app.nintendo.net"), "Content-Type: " + std::string(value),
		                     "X-Boss-Digest: " + hex(digest), "X-Boss-UniqueId: " + hex(id)})
		{
			auto* next = curl_slist_append(headers, header.c_str());
			if (!next)
			{
				curl_slist_free_all(headers);
				curl_easy_cleanup(curl);
				return 0;
			}
			headers = next;
		}
		auto target = "http://127.0.0.1:" + std::to_string(number) + "/post";
		long status = 0;
		curl_write_callback discard = [](char*, size_t size, size_t count, void*) { return size * count; };
		if (curl_easy_setopt(curl, CURLOPT_URL, target.c_str()) == CURLE_OK &&
		    curl_easy_setopt(curl, CURLOPT_PROXY, "") == CURLE_OK &&
		    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L) == CURLE_OK &&
		    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers) == CURLE_OK &&
		    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard) == CURLE_OK &&
		    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(body.size())) == CURLE_OK &&
		    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.data()) == CURLE_OK &&
		    curl_easy_perform(curl) == CURLE_OK)
			curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
		curl_easy_cleanup(curl);
		curl_slist_free_all(headers);
		return status;
	}
}
