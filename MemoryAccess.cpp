#include <map>
#include <algorithm>
#include <string>
#include "ItemNotFoundException.h"
#include "MemoryAccess.h"
#include "sqlite3.h"
#include "io.h"

using std::string;

void MemoryAccess::printAlbums() 
{
	if(m_albums.empty()) {
		throw MyException("There are no existing albums.");
	}
	std::cout << "Album list:" << std::endl;
	std::cout << "-----------" << std::endl;
	for (const Album& album: m_albums) 	{
		std::cout << std::setw(5) << "* " << album;
	}
}

bool MemoryAccess::open()
{
		return 0;
}

void MemoryAccess::clear()
{
	m_users.clear();
	m_albums.clear();
	
}

auto MemoryAccess::getAlbumIfExists(const std::string & albumName)
{
	auto result = std::find_if(std::begin(m_albums), std::end(m_albums), [&](auto& album) { return album.getName() == albumName; });

	if (result == std::end(m_albums)) {
		throw ItemNotFoundException("Album not exists: ", albumName);
	}
	return result;

}

Album MemoryAccess::createDummyAlbum(const User& user)
{
	std::stringstream name("Album_" +std::to_string(user.getId()));

	Album album(user.getId(),name.str());

	for (int i=1; i<3; ++i)	{
		std::stringstream picName("Picture_" + std::to_string(i));

		Picture pic(i++, picName.str());
		pic.setPath("C:\\Pictures\\" + picName.str() + ".bmp");

		album.addPicture(pic);
	}

	return album;
}

bool MemoryAccess::createTable(std::string sqlStatement, sqlite3* db)
{
	int res = sqlite3_exec(db, sqlStatement.c_str(), nullptr, nullptr, nullptr);
	if (res != SQLITE_OK)
		return false;
	return true;
}

const std::list<Album> MemoryAccess::getAlbums() 
{
	std::string sql;
	

	return m_albums;

}

const std::list<Album> MemoryAccess::getAlbumsOfUser(const User& user) 
{	
	std::list<Album> albumsOfUser;
	for (auto& album: m_albums)
	{
		if (album.getOwnerId() == user.getId())
		{
			albumsOfUser.push_back(album);
		}
	}
	
	return albumsOfUser;

}

void MemoryAccess::createAlbum(const Album& album)
{
	m_albums.push_back(album);
}

void MemoryAccess::deleteAlbum(const std::string& albumName, int userId)
{
	for (auto iter = m_albums.begin(); iter != m_albums.end(); iter++) 
	{
		if ( iter->getName() == albumName && iter->getOwnerId() == userId )
		{
			
			std::string sql = "delete from albums where name = '";
			sql += albumName;
			sql += "'";
			int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);

			
			auto it = iter->getPictures();
			for (auto i = it.begin(); i != it.end(); i++)
			{
				std::string sql = "delete from pictures where name = '";
				sql += i->getName();
				sql += "'";
				int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
			}
			
			iter = m_albums.erase(iter);
			
		}
	}
}

bool MemoryAccess::doesAlbumExists(const std::string& albumName, int userId) 
{
	for (const auto& album: m_albums) {
		if ( (album.getName() == albumName) && (album.getOwnerId() == userId) ) {
			return true;
		}
	}

	return false;
}

Album MemoryAccess::openAlbum(const std::string& albumName) 
{
	for (auto& album: m_albums)	{
		if (albumName == album.getName()) {
			return album;
		}
	}
	throw MyException("No album with name " + albumName + " exists");
}

void MemoryAccess::addPictureToAlbumByName(const std::string& albumName, const Picture& picture) 
{
	auto result = getAlbumIfExists(albumName);
	
	if (!(*result).doesPictureExists(picture.getName()))
	{
		std::string sql = "Insert into pictures values(name, location, creation_date, album_id) (";
		sql += "'";
		sql += picture.getName();
		sql += "'";
		sql += ",";

		sql += "'";
		sql += picture.getPath();
		sql += "'";
		sql += ",";


		sql += "'";
		sql += picture.getCreationDate();
		sql += "'";
		sql += ",";

		sql += "'";
		//sql += 

		sql += "'";
		sql += ");";
		(*result).addPicture(picture);
	}
		

}

void MemoryAccess::removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName) 
{
	auto result = getAlbumIfExists(albumName);

	(*result).removePicture(pictureName);
}

void MemoryAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	auto result = getAlbumIfExists(albumName);
	(*result).tagUserInPicture(userId, pictureName);
	std::string sql = "Insert into tags values(";
	sql += "'";
	sql += (*result).getPicture(pictureName).getId();
	sql += "'";
	sql += ",";

	sql += "'";
	sql += std::to_string(userId);
	sql += "'";
	sql +=");";
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);


}

void MemoryAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	auto result = getAlbumIfExists(albumName);
	(*result).untagUserInPicture(userId, pictureName);
	std::string sql = "delete from tags where user_id = '";
	sql += std::to_string(userId);
	sql += "'";
	sql += " and picture_id = ";
	sql += std::to_string((*result).getPicture(pictureName).getId());
	sql += "';";
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void MemoryAccess::closeAlbum(Album& pAlbum) 
{
	// basically here we would like to delete the allocated memory we got from openAlbum

	
}

// ******************* User ******************* 
void MemoryAccess::printUsers()
{
	std::cout << "Users list:" << std::endl;
	std::cout << "-----------" << std::endl;
	for (const auto& user: m_users) {
		std::cout << user << std::endl;
	}
}

User MemoryAccess::getUser(int userId) {
	for (const auto& user : m_users) {
		if (user.getId() == userId) {
			return user;
		}
	}

	throw ItemNotFoundException("User", userId);
}

void MemoryAccess::createUser(User& user)
{
	m_users.push_back(user);
	
	std::string sql = "Insert into users values(name) ('";
	sql += user.getName();
	sql += "');";
	int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void MemoryAccess::deleteUser(const User& user)
{
	if (doesUserExists(user.getId()))
	{
		std::string sql = "delete from users where name = '";
		sql += user.getName();
		sql += "';";
		int res = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
		std::list<Album>::iterator it = this->m_albums.begin();
		for (it; it != this->m_albums.end();)
		{
			if (it->getOwnerId() == user.getId())
			{
				this->m_albums.remove(*it);
				it = this->m_albums.begin();
			}
			else
			{
				it++;
			}
		}
		
		for (auto iter = m_users.begin(); iter != m_users.end(); ++iter) {
			if (*iter == user) {
				iter = m_users.erase(iter);
				return;
			}
		}
		
	}
}

bool MemoryAccess::doesUserExists(int userId) 
{
	auto iter = m_users.begin();
	for (const auto& user : m_users) {
		if (user.getId() == userId) {
			return true;
		}
	}
	
	return false;
}


// user statistics
int MemoryAccess::countAlbumsOwnedOfUser(const User& user) 
{
	int albumsCount = 0;

	for (const auto& album: m_albums) {
		if (album.getOwnerId() == user.getId()) {
			++albumsCount;
		}
	}

	return albumsCount;
}

int MemoryAccess::countAlbumsTaggedOfUser(const User& user) 
{
	int albumsCount = 0;

	for (const auto& album: m_albums) {
		const std::list<Picture>& pics = album.getPictures();
		
		for (const auto& picture: pics)	{
			if (picture.isUserTagged(user))	{
				albumsCount++;
				break;
			}
		}
	}

	return albumsCount;
}

int MemoryAccess::countTagsOfUser(const User& user) 
{
	int tagsCount = 0;

	for (const auto& album: m_albums) {
		const std::list<Picture>& pics = album.getPictures();
		
		for (const auto& picture: pics)	{
			if (picture.isUserTagged(user))	{
				tagsCount++;
			}
		}
	}

	return tagsCount;
}

float MemoryAccess::averageTagsPerAlbumOfUser(const User& user) 
{
	int albumsTaggedCount = countAlbumsTaggedOfUser(user);

	if ( 0 == albumsTaggedCount ) {
		return 0;
	}

	return static_cast<float>(countTagsOfUser(user)) / albumsTaggedCount;
}

User MemoryAccess::getTopTaggedUser()
{
	std::map<int, int> userTagsCountMap;

	auto albumsIter = m_albums.begin();
	for (const auto& album: m_albums) {
		for (const auto& picture: album.getPictures()) {
			
			const std::set<int>& userTags = picture.getUserTags();
			for (const auto& user: userTags ) {
				//As map creates default constructed values, 
				//users which we haven't yet encountered will start from 0
				userTagsCountMap[user]++;
			}
		}
	}

	if (userTagsCountMap.size() == 0) {
		throw MyException("There isn't any tagged user.");
	}

	int topTaggedUser = -1;
	int currentMax = -1;
	for (auto entry: userTagsCountMap) {
		if (entry.second < currentMax) {
			continue;
		}

		topTaggedUser = entry.first;
		currentMax = entry.second;
	}

	if ( -1 == topTaggedUser ) {
		throw MyException("Failed to find most tagged user");
	}

	return getUser(topTaggedUser);
}

Picture MemoryAccess::getTopTaggedPicture()
{
	int currentMax = -1;
	const Picture* mostTaggedPic = nullptr;
	for (const auto& album: m_albums) {
		for (const Picture& picture: album.getPictures()) {
			int tagsCount = picture.getTagsCount();
			if (tagsCount == 0) {
				continue;
			}

			if (tagsCount <= currentMax) {
				continue;
			}

			mostTaggedPic = &picture;
			currentMax = tagsCount;
		}
	}
	if ( nullptr == mostTaggedPic ) {
		throw MyException("There isn't any tagged picture.");
	}

	return *mostTaggedPic;	
}

std::list<Picture> MemoryAccess::getTaggedPicturesOfUser(const User& user)
{
	std::list<Picture> pictures;

	for (const auto& album: m_albums) {
		for (const auto& picture: album.getPictures()) {
			if (picture.isUserTagged(user)) {
				pictures.push_back(picture);
			}
		}
	}

	return pictures;
}
