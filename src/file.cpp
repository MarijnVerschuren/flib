//
// Created by marijn on 1/8/25.
//

#include "file.hpp"



/*<!
 * file_exception
 */
constexpr str_t file_exception_msg[] = {
	"FILE NOT FOUND: ",
	"MAGIC MISMATCH: ",
	"FILE CORRUPTED: "
};


template<file_exception_t T> file_exception<T>::file_exception(str_t file) {
	this->file = file;
	this->msg = (str_t)malloc(strlen(file) + strlen(file_exception_msg[T]));
	sprintf((char*)this->msg, "%s%s", file_exception_msg[T], file);
}
template<> file_exception<NOT_FOUND>::file_exception(str_t file);
template<> file_exception<MAGIC_MISMATCH>::file_exception(str_t file);
template<> file_exception<FILE_CORRUPTED>::file_exception(str_t file);

template<file_exception_t T> file_exception<T>::~file_exception(void) { free((void*)this->msg); }
template<> file_exception<NOT_FOUND>::~file_exception(void);
template<> file_exception<MAGIC_MISMATCH>::~file_exception(void);
template<> file_exception<FILE_CORRUPTED>::~file_exception(void);

template<file_exception_t T> str_t file_exception<T>::what(void) const noexcept { return this->msg; }
template<> str_t file_exception<NOT_FOUND>::what(void) const noexcept;
template<> str_t file_exception<MAGIC_MISMATCH>::what(void) const noexcept;
template<> str_t file_exception<FILE_CORRUPTED>::what(void) const noexcept;



/*<!
 * memory exception
 */
memory_exception::memory_exception(str_t func) {
	this->func = func;
	this->msg = (str_t)malloc(strlen(func) + 21);
	sprintf((char*)this->msg, "MEMORY EXCEPTION IN: %s", func);
}
memory_exception::~memory_exception(void) {
	free((void*)this->msg);
}

str_t memory_exception::what(void) const noexcept { return this->msg; }



/*<!
 * file
 */
file_t::file_t(str_t fname, uint32_t permission) {
	this->fname = fname;  // TODO: open seperate
	this->permission = permission;
}

void file_t::open(oflag_t flags) {
	this->fd = ::open(this->fname, flags, this->permission);
	if (fd < 0) { throw file_exception<NOT_FOUND>(fname); }
}

void file_t::close(void) {
	if (this->fd < 0) { return; }
	::close(this->fd); this->fd = -1;
}

uint32_t file_t::size(void) const {
	uint32_t position = tell();
	::lseek(this->fd, 0, SEEK_END);
	uint32_t size = tell();
	::lseek(this->fd, position, SEEK_START);
	return size;
}

