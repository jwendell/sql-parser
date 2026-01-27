#pragma once

#include "SQLStatement.h"

namespace hsql {

// Represents SQL Prepare statements.
// Example: PREPARE test FROM 'SELECT * FROM test WHERE a = ?;'
struct PrepareStatement : SQLStatement {
  PrepareStatement();
  ~PrepareStatement() override;

  void tablesAccessed(TableAccessMap&) const override {}

  char* name;

  // The query that is supposed to be prepared.
  char* query;
};

}  // namespace hsql
