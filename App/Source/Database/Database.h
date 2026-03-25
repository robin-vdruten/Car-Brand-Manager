#pragma once
#include <MariadbConnector/include/mariadb/conncpp.hpp>

#include <memory>
#include <iostream>

class BaseData
{
public:
	virtual ~BaseData() = default;
	virtual void load(sql::ResultSet& res) = 0;
	
	virtual const char* Query() = 0;
};

class IProcedureBinder {
public:
	virtual ~IProcedureBinder() = default;
	virtual void BindParameters(sql::CallableStatement* stmt) const = 0;
	virtual void BindInsertParameters(sql::CallableStatement* stmt) const = 0;
	virtual void BindDeleteParameters(sql::CallableStatement* stmt) const = 0;
};

template <typename T>
class ProcedureBinder : public IProcedureBinder {
	const T& data;
public:
	explicit ProcedureBinder(const T& d) : data(d) {}

	void BindParameters(sql::CallableStatement* stmt) const override {}
	void BindInsertParameters(sql::CallableStatement* stmt) const override {}
	void BindDeleteParameters(sql::CallableStatement* stmt) const override {}
};

struct Connector
{
	std::string Host;
	std::string User;
	std::string Password;
};

class Database {
public:
	Database(const Connector& con);

	void Init();
	void Shutdown();


	template <typename T>
		requires std::derived_from<T, BaseData>
	T GetData() {
		T data;

		auto stmt = std::unique_ptr<sql::Statement>(m_Con->createStatement());
		auto res = std::unique_ptr<sql::ResultSet>(stmt->executeQuery(data.Query()));

		data.load(*res);
		return data;
	}

	template <typename T>
		requires std::derived_from<T, BaseData>
	T GetData(const std::string& query) {
		T data;

		auto stmt = std::unique_ptr<sql::Statement>(m_Con->createStatement());
		auto res = std::unique_ptr<sql::ResultSet>(stmt->executeQuery(query));

		data.load(*res);
		return data;
	}

	template <typename T>
	void CallProcedure(const std::string& procedureName, const T& data) {
		auto stmt = std::unique_ptr<sql::CallableStatement>(m_Con->prepareCall(procedureName));

		ProcedureBinder<T> binder(data);
		binder.BindParameters(stmt.get());

		stmt->executeQuery();
	}

	template <typename T>
	void CallInsertProcedure(const std::string& procedureName, const T& data) {
		auto stmt = std::unique_ptr<sql::CallableStatement>(m_Con->prepareCall(procedureName));

		ProcedureBinder<T> binder(data);
		binder.BindInsertParameters(stmt.get());

		stmt->executeQuery();
	}

	template <typename T>
	void CallDeleteProcedure(const std::string& procedureName, const T& data) {
		auto stmt = std::unique_ptr<sql::CallableStatement>(m_Con->prepareCall(procedureName));

		ProcedureBinder<T> binder(data);
		binder.BindDeleteParameters(stmt.get());

		stmt->executeQuery();
	}

private:
	Connector m_Connector;

	std::unique_ptr<sql::Connection> m_Con;
};