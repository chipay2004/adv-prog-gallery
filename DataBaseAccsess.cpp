#include "DataBaseAccsess.h"
#include <io.h>

using std::string;
std::list<Album> albums;

int getAlbumSql(void* data, int argc, char** argv, char** azColName)
{
	
	Album* album_one;
	for (int i = 1; i < argc; i++)
	{
		
		if (azColName[i] == "NAME")
		{
			album_one->setName(argv[i]);
		}
		i++;
		if (azColName[i] == "USER_ID")
		{
			album_one->setOwner(atoi(argv[i]));
		}
		i++;
		if (azColName[i] == "CREATION_DATE")
		{
			album_one->setCreationDate(argv[i]);
		}
		albums.push_back(*album_one);
		i++;
		album_one = nullptr;
	}
	return 0;
}


const std::list<Album> DataBaseAccsess::getAlbums()
{
	string sql = "select * from albums";
	int res= sqlite3_exec(db, sql.c_str(), getAlbumSql, nullptr, nullptr);



    return std::list<Album>();
}

bool DataBaseAccsess::open()
{

	string dbFileName = "GalleryDB.sqlite";
	int doesFileExist = _access(dbFileName.c_str(), 0);
	int res = sqlite3_open(dbFileName.c_str(), &this->db);


	if (res != SQLITE_OK)
	{
		this->db = nullptr;
		std::cout << "Failed to open DB" << std::endl;
		return -1;
	}
	if (doesFileExist == -1)
	{
		std::string sqlStatement = "CREATE TABLE users(ID INTEGER PRIMARY KEY, Name TEXT);";
		createTable(sqlStatement, db);

		sqlStatement = "CREATE TABLE ALBUMS(ID INTEGER PRIMARY KEY, Name TEXT, CREATION_DATE TEXT, USER_ID INTEGER,  FOREIGN KEY(USER_ID) REFERENCES USERS(ID));";
		createTable(sqlStatement, db);

		sqlStatement = "CREATE TABLE TAGS(ID INTEGER PRIMARY KEY, Name TEXT, CREATION_DATE TEXT, USER_ID INTEGER,  FOREIGN KEY(USER_ID) REFERENCES USERS(ID));";
		createTable(sqlStatement, db);

	}

	return 0;
}



void DataBaseAccsess::clear()
{
	;
	
}


void DataBaseAccsess::deleteAlbum(const std::string& albumName, int userId)
{
	for (std::list<Picture>::iterator it = this->openAlbum(albumName).getPictures().begin(); it != this->openAlbum(albumName).getPictures().end(); it++)
	{
		this->removePictureFromAlbumByName(albumName, it->getName());
	}

	std::string sql = "delete from albums where name = '" + albumName + "' and user_id = '" + std::to_string(userId) + "'" ;
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
	
	
	

	
		/*std::string sql = "delete from pictures where name = '";
		sql += i->getName();
		sql += "'";
			int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
		}*/
	
}



void DataBaseAccsess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	
	
	std::string sql = "Insert into tags values(";
	sql += "'";
	sql += this->openAlbum(albumName).getPicture(pictureName).getId();
	sql += "'";
	sql += ",";

	sql += "'";
	sql += std::to_string(userId);
	sql += "'";
	sql += ");";
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);


}


void DataBaseAccsess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	
	std::string sql = "delete from tags where user_id = '";
	sql += std::to_string(userId);
	sql += "'";
	sql += " and picture_id = ";
	sql += std::to_string(this->openAlbum(albumName).getPicture(pictureName).getId());
	sql += "';";
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}


void DataBaseAccsess::createUser(User& user)
{


	std::string sql = "Insert into users values(name) ('";
	sql += user.getName();
	sql += "');";
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}


void DataBaseAccsess::deleteUser(const User& user)
{
	if (doesUserExists(user.getId()))
	{
		std::string sql = "delete from users where name = '";
		sql += user.getName();
		sql += "';";
		int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
	}
}