#include "config.hpp"
#include "httplib.h"

using namespace httplib;

int main()
{
	config_parse_env();
	config_print(config_global());

	Client cli("localhost", config_global().port);

	Headers headers = { { "X-Device-Id", "user-1" } };

	Response claim = cli.Get("daily/claim", headers).value();
	std::cout << "claim: status=" << claim.status << " " << claim.body << std::endl;

	Response collection = cli.Get("collection", headers).value();
	std::cout << "collection: status=" << collection.status << " " << collection.body << std::endl;
}
