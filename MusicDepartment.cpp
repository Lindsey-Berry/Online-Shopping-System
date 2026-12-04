#include "MusicDepartment.hpp"

MusicDepartment::MusicDepartment() : Department("Music", 2)
{

}

std::string MusicDepartment::getDepartmentType() const
{
	return "Music Department";
}