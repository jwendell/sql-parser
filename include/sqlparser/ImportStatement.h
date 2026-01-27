#pragma once

#include "ImportExportOptions.h"
#include "SQLStatement.h"

namespace hsql {

// Represents SQL Import statements.
struct ImportStatement : SQLStatement {
  ImportStatement(ImportType type);
  ~ImportStatement() override;

  void tablesAccessed(TableAccessMap& accessMap) const override {
    if (tableName != nullptr) {
      TableAccess::addOperation(accessMap, tableName, schema, TableAccess::OpImport);
    }
  }

  ImportType type;
  char* filePath;
  char* schema;
  char* tableName;
  Expr* whereClause;
  char* encoding;
  CsvOptions* csv_options;
};

}  // namespace hsql
