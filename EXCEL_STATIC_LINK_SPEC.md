# Static-link the DuckDB `excel` extension into the duckdb-swift fork

## Goal
Statically link the out-of-tree `excel` extension (native `.xlsx` `COPY`/`read_xlsx`)
into `rsnair2/duckdb-swift` so the signed/notarized Peekeasy app needs NO bundled
`excel.duckdb_extension`, NO `allow_unsigned_extensions`, and NO runtime `LOAD`.

## Fixed facts
- Fork: `rsnair2/duckdb-swift`, base revision `b7432409c4b02604118d5997973ca15384c84706`
  (adds public `interrupt()` / `queryProgress()` — MUST be preserved).
- Vendored DuckDB: **v1.6.0-dev11145**, source id **3305afbcb0**.
- Excel repo: `github.com/duckdb/duckdb-excel` (src cloned at 854b063 in ../duckdb-excel).
  NOTE its DuckDB submodule pins 8a58519… (NEWER than ours) → reconcile C++ API drift by
  compile-and-fix against OUR vendored headers, do NOT bump our DuckDB.
- Excel deps (vcpkg): **expat**, **zlib**, **minizip-ng** (default-features off, `zlib` only).

## Excel extension sources (from ../duckdb-excel/src/excel)
- excel_extension.cpp
- xlsx/{zip_file,read_xlsx,copy_xlsx}.cpp
- numformat/{nf_calendar,nf_localedata,nf_zformat}.cpp
- headers under include/ and numformat/include/

## Registration mechanism (mirror parquet/json/icu)
Edit `Sources/Cduckdb/duckdb/generated_extension_loader_package_build.cpp`:
- `#define DUCKDB_EXTENSION_EXCEL_LINKED 1`
- `#include "excel_extension.hpp"`
- in `LoadExtension`: `if (extension=="excel"){ db.LoadStaticExtension<ExcelExtension>(); return LOADED; }`
- add `"excel",` to `LinkedExtensions()`

## Work plan (commit to branch `excel-static-link` after EACH step)
1. Vendor excel src → `Sources/Cduckdb/duckdb/extension/excel/` (mirror icu layout).
2. Vendor deps under `extension/excel/third_party/{expat,zlib,minizip-ng}` (only the .c
   needed for a zlib-backed minizip-ng; expat with XML_STATIC, no DTD/NS as excel needs).
3. Add unity/individual sources to `Package.swift` Cduckdb `sources` + `cSettings`/
   `cxxSettings` include paths + defines (XML_STATIC, HAVE_ZLIB, MZ_ZIP_NO_* as needed).
4. Register in generated_extension_loader_package_build.cpp (above).
5. Build harness: `swift build` a tiny SwiftPM exe that opens an in-memory DB, runs
   `CREATE TABLE t AS SELECT …; COPY t TO 'out.xlsx' (FORMAT xlsx);` then `SELECT * FROM
   read_xlsx('out.xlsx')`. Iterate compiles under `ci-cd/with-host-lock.sh`.
6. Validate: out.xlsx is a valid zip with xl/worksheets/sheet1.xml AND read_xlsx round-trips.

## STOP for review before: pushing the fork, re-pinning app/project.yml, removing
## app/Resources/excel.duckdb_extension, or editing AnalysisEngine.swift.

## Peekeasy-side integration (done by main session AFTER fork validated)
- push fork revision; re-pin `app/project.yml` DuckDB `revision:`
- remove `app/Resources/excel.duckdb_extension` + its bundling
- AnalysisEngine.swift: drop `loadBundledExcelExtension`, `excelExtensionAvailable = true`
  unconditionally, drop `allow_unsigned_extensions`, KEEP multi-sheet Swift writer
  (native multi-sheet broken in this DuckDB per #550), simplify `exportXLSX`.
- build + test native single-sheet `COPY (FORMAT xlsx)`.

## Rules
- Durable only (this dir). NEVER /tmp. Commit progress to git each milestone.
- Heavy builds via `~/Studio/Peekeasy/ci-cd/with-host-lock.sh <label> -- <cmd>`.
- Do not touch the running app's DerivedData; this is an isolated SwiftPM build.
