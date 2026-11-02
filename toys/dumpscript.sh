set -o errexit

make libpsx
make toys_filelink_extr
make toys_tblendswap
make toys_scriptgen

#./toys_filelink_extr "disc/files/FILELINK.BIN" "rsrc_raw/FILELINK"
./toys_tblendswap "table/orig/toys.tbl" > "table/orig/toys_rev.tbl"
./toys_tblendswap "table/orig/toys_saveload.tbl" > "table/orig/toys_saveload_rev.tbl"
./toys_scriptgen
