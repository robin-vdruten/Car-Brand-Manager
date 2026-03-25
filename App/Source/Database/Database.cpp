#include "Database.h"

#include <print>
#include <stdexcept>

Database::Database(const Connector& con)
	: m_Connector(con)
{
	
}

void Database::Init()
{
	try
	{
		sql::Driver* driver = sql::mariadb::get_driver_instance();

		sql::SQLString url(m_Connector.Host);
		sql::Properties properties({ {"user", m_Connector.User}, {"password", m_Connector.Password} });

		m_Con.reset(driver->connect(url, properties));
	}
	catch (...)
	{
		std::println("failed to init database");
	}

}

void Database::Shutdown()
{
	m_Con->close();
}

