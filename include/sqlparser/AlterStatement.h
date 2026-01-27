#pragma once

#include "SQLStatement.h"

namespace hsql {

enum ActionType {
  DropColumn,
};

struct AlterAction {
  AlterAction(ActionType type);
  ActionType type;
  virtual ~AlterAction();
};

struct DropColumnAction : AlterAction {
  DropColumnAction(char* column_name);
  char* columnName;
  bool ifExists;

  ~DropColumnAction() override;
};

// Represents SQL Alter Table statements.
// Example "ALTER TABLE students DROP COLUMN name;"
struct AlterStatement : SQLStatement {
  AlterStatement(char* name, AlterAction* action);
  ~AlterStatement() override;

  void tablesAccessed(TableAccessMap& accessMap) const override {
    if (name != nullptr) {
      TableAccess::addOperation(accessMap, name, schema, TableAccess::OpAlter);
    }
  }

  char* schema;
  bool ifTableExists;
  char* name;
  AlterAction* action;
};

}  // namespace hsql
