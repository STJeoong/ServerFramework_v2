#pragma once
#include <boost/asio.hpp>
class World
{
public:
	static void setFPS(int fps);
	static const std::chrono::milliseconds& dt();
	static void update(const boost::system::error_code& err);
};