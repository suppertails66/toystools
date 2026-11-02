
set -o errexit

mkdir -p toys

for file in slip/Slip*{.h,.cpp}; do
#  echo $file
  
  base=$(basename $file)
  unprefixed=${base:4}
  newname=toys/Toys${unprefixed}
  echo $newname
  
  cp $file $newname
  
  rpl "SLIP" "TOYS" $newname
  rpl "Slip" "Toys" $newname
  rpl "slip" "toys" $newname
  rpl "Md" "Psx" $newname
done
