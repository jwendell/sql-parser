#ifndef SQLPARSER_EXPORT_STATEMENT_H
#define SQLPARSER_EXPORT_STATEMENT_H

#include "ImportExportOptions.h"
#include "SQLStatement.h"
#include "SelectStatement.h"

namespace hsql {
// Represents SQL Export statements.
struct ExportStatement : SQLStatement {
  ExportStatement(ImportType type);
  ~ExportStatement() override;

  void tablesAccessed(TableAccessMap& accessMap) const override {
    if (select != nullptr) {
      select->tablesAccessed(accessMap);
    }
    if (tableName != nullptr) {
      TableAccess::addOperation(accessMap, tableName, schema, TableAccess::OpExport);
    }
  }

  // ImportType is used for compatibility reasons
  ImportType type;
  char* filePath;
  char* schema;
  char* tableName;
  SelectStatement* select;
  char* encoding;
  CsvOptions* csv_options;
};

}  // namespace hsql

#endif
