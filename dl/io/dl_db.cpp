#include "dl_db.h"

#include <sqlite3.h>

#include "io/dl_log.h"

namespace dl::DB
{

bool Sqlite::Open(std::string_view path_name)
{
	int rc = sqlite3_open(path_name.data(), &_data);
	if (rc != 0) 
	{
		log_err("数据库打开失败：{}, {}", path_name, sqlite3_errmsg(_data));
		return false;
	}
	return true;
}

// 行回调
int SqliteCallback(void* user_data, int argc, char** argv, char** col_name)
{
	Vector2<std::string>& ret = *(Vector2<std::string>*)user_data;
	if (ret.GetWidth() == 0)
		ret.Resize({ (unsigned)argc, 0 });

	std::vector<std::string> vec;
	vec.resize(argc);
	for (int i = 0; i < argc; ++i) 
	{
		if(argv[i])
			vec[i] = argv[i];
	}
	ret.PushBack(vec);
	return 0;
}

dl::Vector2<std::string> Sqlite::Exec(std::string_view str)
{
	dl::Vector2<std::string> ret;

	char* err_msg;
	int rc = sqlite3_exec(_data, str.data(), SqliteCallback, &ret, &err_msg);
	if (rc != SQLITE_OK) 
	{
		log_err("操作失败：{}，{}", str, err_msg);
		sqlite3_free(err_msg);
	}
	return ret;
}

Sqlite::~Sqlite()
{
	sqlite3_close(_data);
}


}