#pragma once

char** file_read(const char* filename, const char** error);
void file_free(char** content);