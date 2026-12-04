#include "database.hpp"

#include "base/log.hpp"
#include "sqlite3.h"

#ifdef __ANDROID__
#include <SDL2/SDL_rwops.h>
#include <SDL2/SDL_system.h>
#include <filesystem>
#include <fstream>
#include <vector>
#endif

namespace blunted {

Database::Database() : db(0) {}

Database::~Database() {
  if (db)
    sqlite3_close(db);
}

bool Database::Load(const std::string& filename) {
  // close previously opened db
  if (db)
    sqlite3_close(db);
  db = nullptr;

  std::string resolvedFilename = filename;
#ifdef __ANDROID__
  if (!filename.empty() && filename[0] != '/') {
    const char* internalPath = SDL_AndroidGetInternalStoragePath();
    if (internalPath) {
      std::filesystem::path targetPath = std::filesystem::path(internalPath) / filename;
      if (!std::filesystem::exists(targetPath)) {
        SDL_RWops* rw = SDL_RWFromFile(filename.c_str(), "rb");
        if (rw) {
          std::error_code ec;
          std::filesystem::create_directories(targetPath.parent_path(), ec);
          Sint64 size = SDL_RWsize(rw);
          if (size > 0) {
            std::vector<char> buffer(static_cast<size_t>(size));
            SDL_RWread(rw, buffer.data(), 1, static_cast<size_t>(size));
            std::ofstream out(targetPath, std::ios::binary);
            if (out.is_open()) {
              out.write(buffer.data(), buffer.size());
            }
          }
          SDL_RWclose(rw);
        }
      }
      resolvedFilename = targetPath.string();
    }
  }
#endif

  if (sqlite3_open_v2(resolvedFilename.c_str(), &db, SQLITE_OPEN_READWRITE, 0) != SQLITE_OK) {
    // SQLite allocates a handle even when opening fails; queries must not use it.
    sqlite3_close(db);
    db = nullptr;
    return false;
  }
  return true;
}

std::unique_ptr<DatabaseResult> Database::Query(const std::string& query) {
  auto dbresult = std::make_unique<DatabaseResult>();
  if (!db) {
    lastError = "no database is open";
    Log(e_Error, "Database", "Query", "No database is open for query: '" + query + "'");
    return dbresult;
  }
  lastError.clear();

  int rows = 0;
  int columns = 0;
  char** result = nullptr;
  char* errorMsg = nullptr;

  const int returnValue = sqlite3_get_table(db, query.c_str(), &result, &rows, &columns, &errorMsg);
  if (returnValue != SQLITE_OK || errorMsg) {
    const std::string errorMsgStr = errorMsg ? errorMsg : sqlite3_errstr(returnValue);
    if (errorMsg)
      sqlite3_free(errorMsg);
    sqlite3_free_table(result);
    // Not fatal: callers check for an empty result, and a damaged or foreign
    // database (a League save, an import) should not quit the game.
    lastError = errorMsgStr;
    Log(e_Error, "Database", "Query",
        "SQLite error message: '" + errorMsgStr + "' for query: '" + query + "'");
    return dbresult;
  }

  // header
  for (int i = 0; i < columns; i++) {
    // printf("1st row heading: %s\n", result[i]);
    dbresult->header.push_back(result[i]);
  }

  // data
  for (int r = 0; r < rows; r++) {
    std::vector<std::string> tmpRow;
    for (int c = 0; c < columns; c++) {
      if (result[(r + 1) * columns + c] == nullptr) {
        tmpRow.push_back("");
      } else {
        // printf("data: %s\n", result[(r + 1) * columns + c]);
        tmpRow.push_back(result[(r + 1) * columns + c]);
      }
    }
    dbresult->data.push_back(tmpRow);
  }

  sqlite3_free_table(result);

  return dbresult;
}

}  // namespace blunted
