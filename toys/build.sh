set -o errexit

echo "*******************************************************************************"
echo "Updating build information..."
echo "*******************************************************************************"

buildStartTime=$(date)

# build counter for tracking just how many builds this goes through
if [ ! -e "build_counter.txt" ]; then
  printf "0" > "build_counter.txt"
fi

lastBuildNum=$(cat "build_counter.txt")
currentBuildNum=$((lastBuildNum + 1))
printf "$currentBuildNum" > "build_counter.txt"


if [ ! -e "build_log.txt" ]; then
  > "build_log.txt"
else
  printf "\\n\\n" >> "build_log.txt"
fi
printf "Build $currentBuildNum\\n  Started:   $buildStartTime" >> "build_log.txt"

# prerendering baked-in text for graphics is pretty slow due partly to
# imagemagick being kind of slow to being with and partly due to lazily
# saving the intermediate files to disk and reading them back in over and over,
# so set this to a nonzero value to turn it off for faster build times
# when testing.
textRendersOff=0

echo "*******************************************************************************"
echo "Setting up environment..."
echo "*******************************************************************************"

LOCALEID=$1

if [ "$1" = "" ]; then
#   echo "Usage: build.sh <region>"
#   echo "Regions: en"
# #   echo "Platforms: native"
#   exit 0;
  LOCALEID="en"
fi

BASE_PWD=$PWD
PATH=".:$PATH"
DISCASTER="../discaster/discaster"
ARMIPS="./armips/build/armips"

mkdir -p out

function remapPalette() {
  oldFile=$1
  palFile=$2
  newFile=$3
  
  if [ "$newFile" == "" ]; then
    newFile=$oldFile
  fi
  
  convert "$oldFile" -dither None -remap "$palFile" PNG32:$newFile
}

function remapPaletteOverwrite() {
  newFile=$1
  palFile=$2
  
  remapPalette $newFile $palFile $newFile
}

# function remapPaletteDithered() {
#   oldFile=$1
#   palFile=$2
#   newFile=$3
#   
#   convert "$oldFile" -dither Riemersma -remap "$palFile" PNG32:$newFile
# }

echo "*******************************************************************************"
echo "Building tools..."
echo "*******************************************************************************"

make

if [ ! -e $ARMIPS ]; then
  
  echo "********************************************************************************"
  echo "Building armips..."
  echo "********************************************************************************"
  
  cd armips
    mkdir build && cd build
    cmake -DCMAKE_BUILD_TYPE=Release ..
#     make
    cmake --build .
  cd $BASE_PWD
  
fi

echo "*******************************************************************************"
echo "Copying game files..."
echo "*******************************************************************************"

#rm -r -f out/files
#if [ ! -e out/files ]; then
  mkdir -p out/files
  cp -r disc/files/* out/files
#fi

mkdir -p out/rsrc_raw
cp -r rsrc_raw/* out/rsrc_raw

rm -rf "out/rsrc"
cp -r "rsrc/${LOCALEID}" "out/rsrc"

rm -rf "out/font_raw"
# cp -r "font/${LOCALEID}" "out/font"
cp -r "font" "out/font_raw"

echo "*******************************************************************************"
echo "Building font..."
echo "*******************************************************************************"

# i'm quite fed up with the game's original standard font palette.
# there's an extremely steep drop-off from dark to light colors that completely
# destroys the color granularity and makes almost any font that's converted
# for the palette look horrible.
# it's quite bizarre, considering the alternate text colors don't have this
# problem.
# so i'm generating a new palette that just does a linear interpolation from
# the darkest to lightest shades to get something a little more reasonable.
psx_genchrompal 0x08 0x00 0x00 0xc5 0xb4 0xa4 "out/rsrc_raw/pal/font_main_newshades.pal" "out/rsrc_raw/pal/font_main_newshades.png" --numcolors 8
# TODO: also patch the load menu's separate font palette
datpatch "out/rsrc/grppack/10/pal/000.bin" "out/rsrc/grppack/10/pal/000.bin" \
  "out/rsrc_raw/pal/font_main_newshades.pal" 2
datpatch "out/rsrc/grppack/10/pal/001.bin" "out/rsrc/grppack/10/pal/001.bin" \
  "out/rsrc_raw/pal/font_main_newshades.pal" 2
datpatch "out/rsrc/grppack/10/pal/002.bin" "out/rsrc/grppack/10/pal/002.bin" \
  "out/rsrc_raw/pal/font_main_newshades.pal" 2
datpatch "out/rsrc/grppack/10/pal/003.bin" "out/rsrc/grppack/10/pal/003.bin" \
  "out/rsrc_raw/pal/font_main_newshades.pal" 2
# the built-in icons have to be remapped to this new color set
# TODO: make this a hard edit and remove these extra conversions
psx_rawimg_extr "out/rsrc/grppack/10/pal/000.bin" "out/rsrc_raw/pal/font_main_newshades.png" 16 1 16
remapPaletteOverwrite "out/font_raw/${LOCALEID}/std/sheet.png" "out/rsrc_raw/pal/font_main_newshades.png"
remapPaletteOverwrite "out/font_raw/${LOCALEID}/std_bold/sheet.png" "out/rsrc_raw/pal/font_main_newshades.png"
remapPaletteOverwrite "out/font_raw/${LOCALEID}/std_italic/sheet.png" "out/rsrc_raw/pal/font_main_newshades.png"
remapPaletteOverwrite "out/font_raw/${LOCALEID}/std_narrow/sheet.png" "out/rsrc_raw/pal/font_main_newshades.png"
  
# decolorized fonts for prerendering scene subtitles
# cp -r "out/font_raw/${LOCALEID}/scene" "out/font_raw/${LOCALEID}/scene_decolor"
# cp -r "out/font_raw/${LOCALEID}/scene_italic" "out/font_raw/${LOCALEID}/scene_italic_decolor"
# decolorizeImg "out/font_raw/${LOCALEID}/scene_decolor/sheet.png" "rsrc_raw/grppack/1024/pal/006.bin" 4
# decolorizeImg "out/font_raw/${LOCALEID}/scene_italic_decolor/sheet.png" "rsrc_raw/grppack/1024/pal/006.bin" 4

toys_fontbuild "out/font/" "${LOCALEID}"

echo "*******************************************************************************"
echo "Building pre-script packs..."
echo "*******************************************************************************"

# HACK: scene32's subtitle palette is broken (loaded to wrong position) and we
# want to use the fixed version.
# this should happen before the script is built in case it affects the
# script-embedded subtitle injection process.
toys_grppack_build "rsrc/orig/grppack_1283_fixed/" "out/rsrc_raw/FILELINK/1283.bin"

echo "*******************************************************************************"
echo "Building script..."
echo "*******************************************************************************"

mkdir -p out/scripttxt
mkdir -p out/scriptwrap
mkdir -p out/script

toys_scriptimport "$LOCALEID"

toys_scriptwrap "out/scripttxt/spec.txt" "out/scriptwrap/spec.txt" "$LOCALEID"

toys_scriptbuild "out/scriptwrap/" "out/script/" "$LOCALEID"

echo "*******************************************************************************"
echo "Building graphics..."
echo "*******************************************************************************"

# function composeOverImg() {
#   outFile=$1
#   overlayFile=$2
#   xPos=$3
#   yPos=$4
#   
#   convert $outFile\
#     \( $overlayFile \) -geometry +$xPos+$yPos -compose Over -composite\
#     PNG32:$outFile
# }

function composeOverImg() {
  outFile=$1
  overlayFile=$2
  xPos=$3
  yPos=$4
  
  convert $outFile\
    \( $overlayFile \) -geometry +$xPos+$yPos -compose Over -composite\
    PNG32:$outFile
}

function replaceOverImg() {
  outFile=$1
  overlayFile=$2
  xPos=$3
  yPos=$4
  
  convert $outFile\
    \( $overlayFile \) -geometry +$xPos+$yPos -compose Src -define compose:outside-overlay=false -composite\
    PNG32:$outFile
}

function replaceOverImgSet() {
  outFile=$1
  shift
  
  while (( $# )); do
    replaceOverImg $outFile $1 $2 $3
    shift
    shift
    shift
  done
}

function replaceOverImg_withSrcArea() {
  outFile=$1
  overlayFile=$2
  xPos=$3
  yPos=$4
  srcX=$5
  srcY=$6
  srcW=$7
  srcH=$8
  
  convert $outFile\
    \( $overlayFile -crop ${srcW}x${srcH}+${srcX}+${srcY} +repage \) -geometry +$xPos+$yPos -compose Src -define compose:outside-overlay=false -composite\
    PNG32:$outFile
}

function replaceOverImgSet_withSrcArea() {
  outFile_upper=$1
  shift
  
  while (( $# )); do
    replaceOverImg_withSrcArea $outFile_upper $1 $2 $3 $4 $5 $6 $7
    shift
    shift
    shift
    shift
    shift
    shift
    shift
  done
}

function decolorize() {
  filename=$1
  palette=$2
  bpp=$3
  
  palOffset=0
  if [ ! $4 == "" ]; then
    palOffset=$4
  fi
  
  psx_img_decolorize "$filename" "$palette" "$filename" "$bpp" -paloffset "$palOffset"
}

# function decolorizeImg() {
#   imgname=$1
#   palname=$2
#   bpp=$3
#   
#   psx_img_decolorize "$imgname" "$palname" "$imgname" "$bpp"
# }

function decolorizeImgSet() {
  palname=$1
  shift
  bpp=$1
  shift
  
  while (( $# )); do
    imgname=$1
    psx_img_decolorize "$imgname" "$palname" "$imgname" "$bpp"
    shift
  done
  
  
#   psx_img_decolorize "$imgname" "$palname" "$imgname" "$bpp"
}

function buildStdGrpPack() {
  toys_grppack_build "out/rsrc/grppack/$1/" "out/rsrc_raw/FILELINK/$1.bin"
}

function buildStdSpriteSheet() {
  toys_spritesheet_build "out/rsrc_raw/sprites/$1/" "out/rsrc_raw/FILELINK/$1.bin"
}

#=========================
# font
#=========================

#=====
# main
#=====

# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std/sheet.png" 768 0
# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std_narrow/sheet.png" 512 0
# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std_italic/sheet.png" 256 0
# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std_bold/sheet.png" 0 0

# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std/font.png" 768 0
# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std_narrow/font.png" 512 0
# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std_italic/font.png" 256 0
# replaceOverImg "out/rsrc/grppack/10/grp/000.png" "out/font/std_bold/font.png" 0 0
replaceOverImgSet "out/rsrc/grppack/10/grp/000.png" \
  "out/font/std/font.png" 768 0 \
  "out/font/std_narrow/font.png" 512 0 \
  "out/font/std_italic/font.png" 256 0 \
  "out/font/std_bold/font.png" 0 0
decolorize "out/rsrc/grppack/10/grp/000.png" "out/rsrc/grppack/10/pal/000.bin" 4
# toys_grppack_build "out/rsrc/grppack/10" "out/rsrc_raw/FILELINK/10.bin"

buildStdGrpPack 10

#=========================
# overworld
#=========================

#=====
# status
#=====

decolorizeImgSet "out/rsrc_raw/grppack/28/pal/022.bin" 4 \
  "out/rsrc/overworld/status/statmeter_machine.png" \
  "out/rsrc/overworld/status/statmeter_energy.png" \
  "out/rsrc/overworld/status/statmeter_gadget.png" \
  "out/rsrc/overworld/status/statmeter_electric.png" \
  "out/rsrc/overworld/status/statmeter_electric2.png" \
  "out/rsrc/overworld/status/statmeter_chemical.png" \
  "out/rsrc/overworld/status/statmeter_chemical2.png" \
  "out/rsrc/overworld/status/statmeter_design.png"

#=====
# main
#=====

decolorizeImgSet "out/rsrc_raw/grppack/28/pal/013.bin" 4 \
  "out/rsrc/overworld/nametag_en_pete.png"
decolorizeImgSet "out/rsrc_raw/grppack/28/pal/022.bin" 4 \
  "out/rsrc/overworld/nametag_jp_max.png" \
  "out/rsrc/overworld/nametag_jp_mio.png" \
  "out/rsrc/overworld/nametag_jp_beretta.png" \
  "out/rsrc/overworld/nametag_jp_pete.png" \
  "out/rsrc/overworld/location_label_window-0.png" \
  "out/rsrc/overworld/location_label_window-1.png" \
  "out/rsrc/overworld/location_label_window-2.png" \
  "out/rsrc/overworld/task_label_0.png" \
  "out/rsrc/overworld/task_label_1.png" \
  "out/rsrc/overworld/task_label_2.png" \
  "out/rsrc/overworld/task_label_3.png" \
  "out/rsrc/overworld/task_label_4.png" \
  "out/rsrc/overworld/popup_miss.png" \
  "out/rsrc/overworld/popup_findout.png" \
  "out/rsrc/overworld/popup_itemget.png" \
  "out/rsrc/overworld/windowlabel_check.png" \
  "out/rsrc/overworld/windowlabel_item.png" \
  "out/rsrc/overworld/filelabel_item.png" \
  "out/rsrc/overworld/filelabel_loan.png" \
  "out/rsrc/overworld/filelabel_request.png" \
  "out/rsrc/overworld/filelabel_road.png" \
  "out/rsrc/overworld/filelabel_save.png" \
  "out/rsrc/overworld/filelabel_date.png" \
  "out/rsrc/overworld/filelabel_money.png" \
  "out/rsrc/overworld/filelabel_time.png"
decolorizeImgSet "out/rsrc_raw/grppack/28/pal/025.bin" 4 \
  "out/rsrc/overworld/requestlabel_finish.png"
decolorizeImgSet "out/rsrc_raw/grppack/28/pal/026.bin" 4 \
  "out/rsrc/overworld/requestlabel_lost.png"
decolorizeImgSet "out/rsrc_raw/grppack/28/pal/027.bin" 4 \
  "out/rsrc/overworld/requestlabel_work.png" \
  "out/rsrc/overworld/arealist_reqmarker.png"
decolorizeImgSet "out/rsrc_raw/grppack/28/pal/036.bin" 4 \
  "out/rsrc/overworld/windowlabel_work.png" \
  "out/rsrc/overworld/windowlabel_get.png" \
  "out/rsrc/overworld/windowlabel_machinery.png" \
  "out/rsrc/overworld/windowlabel_material.png" \
  "out/rsrc/overworld/windowlabel_request.png"
decolorizeImgSet "out/rsrc_raw/grppack/28/pal/099.bin" 4 \
  "out/rsrc/overworld/filelabel_event.png"

cp "out/rsrc/overworld/sprites/nametags_en.txt" "out/rsrc_raw/sprites/30/item5.txt"
cp "out/rsrc/overworld/sprites/nametags_jp.txt" "out/rsrc_raw/sprites/30/item9.txt"
cp "out/rsrc/overworld/sprites/location_label_window.txt" "out/rsrc_raw/sprites/30/item14.txt"
cp "out/rsrc/overworld/sprites/popup_itemget.txt" "out/rsrc_raw/sprites/30/item116.txt"
cp "out/rsrc/overworld/sprites/popup_miss.txt" "out/rsrc_raw/sprites/30/item120.txt"
cp "out/rsrc/overworld/sprites/popup_findout.txt" "out/rsrc_raw/sprites/30/item121.txt"
cp "out/rsrc/overworld/sprites/windowlabel_check.txt" "out/rsrc_raw/sprites/30/item124.txt"
cp "out/rsrc/overworld/sprites/windowlabel_item.txt" "out/rsrc_raw/sprites/30/item128.txt"
cp "out/rsrc/overworld/sprites/requestlabel_work.txt" "out/rsrc_raw/sprites/30/item136.txt"
cp "out/rsrc/overworld/sprites/requestlabel_finish.txt" "out/rsrc_raw/sprites/30/item137.txt"
cp "out/rsrc/overworld/sprites/requestlabel_lost.txt" "out/rsrc_raw/sprites/30/item138.txt"
cp "out/rsrc/overworld/sprites/windowlabel_material.txt" "out/rsrc_raw/sprites/30/item142.txt"
cp "out/rsrc/overworld/sprites/windowlabel_request.txt" "out/rsrc_raw/sprites/30/item146.txt"
cp "out/rsrc/overworld/sprites/windowlabel_get.txt" "out/rsrc_raw/sprites/30/item149.txt"
cp "out/rsrc/overworld/sprites/windowlabel_work.txt" "out/rsrc_raw/sprites/30/item150.txt"
cp "out/rsrc/overworld/sprites/task_label_0.txt" "out/rsrc_raw/sprites/30/item152.txt"
cp "out/rsrc/overworld/sprites/task_label_1.txt" "out/rsrc_raw/sprites/30/item153.txt"
cp "out/rsrc/overworld/sprites/task_label_2.txt" "out/rsrc_raw/sprites/30/item154.txt"
cp "out/rsrc/overworld/sprites/task_label_3.txt" "out/rsrc_raw/sprites/30/item155.txt"
cp "out/rsrc/overworld/sprites/task_label_4.txt" "out/rsrc_raw/sprites/30/item156.txt"
cp "out/rsrc/overworld/sprites/filelabel_save.txt" "out/rsrc_raw/sprites/30/item160.txt"
cp "out/rsrc/overworld/sprites/filelabel_loan.txt" "out/rsrc_raw/sprites/30/item163.txt"
cp "out/rsrc/overworld/sprites/filelabel_item.txt" "out/rsrc_raw/sprites/30/item164.txt"
cp "out/rsrc/overworld/sprites/filelabel_road.txt" "out/rsrc_raw/sprites/30/item165.txt"
cp "out/rsrc/overworld/sprites/filelabel_request.txt" "out/rsrc_raw/sprites/30/item166.txt"
cp "out/rsrc/overworld/sprites/filelabel_event.txt" "out/rsrc_raw/sprites/30/item181.txt"
# NEW FOR TRANSLATION
cp "out/rsrc/overworld/sprites/windowlabel_machinery.txt" "out/rsrc_raw/sprites/30/item196.txt"
cp "out/rsrc/overworld/sprites/arealist_reqmarker.txt" "out/rsrc_raw/sprites/30/item197.txt"

cp "out/rsrc/overworld/sprites/spritesheet30_index.txt" "out/rsrc_raw/sprites/30/index.txt"

cp "out/rsrc/overworld/status/sprites/statmeter_electric.txt" "out/rsrc_raw/sprites/31/item6.txt"
cp "out/rsrc/overworld/status/sprites/statmeter_chemical.txt" "out/rsrc_raw/sprites/31/item7.txt"

#=====
# write to sheet graphic
#=====

#   "out/rsrc/overworld/popup_itemget.png" 224 112 \
replaceOverImgSet "out/rsrc/grppack/28/grp/000.png" \
  "out/rsrc/overworld/nametag_jp_max.png" 0x00 0x80 \
  "out/rsrc/overworld/nametag_jp_mio.png" 0x28 0x80 \
  "out/rsrc/overworld/nametag_jp_beretta.png" 0x40 0x80 \
  "out/rsrc/overworld/nametag_jp_pete.png" 0x68 0x80 \
  "out/rsrc/overworld/nametag_en_pete.png" 0 208 \
  "out/rsrc/overworld/location_label_window-0.png" 224 12 \
  "out/rsrc/overworld/location_label_window-1.png" 232 12 \
  "out/rsrc/overworld/location_label_window-2.png" 240 12 \
  "out/rsrc/overworld/task_label_0.png" 0 96 \
  "out/rsrc/overworld/task_label_1.png" 24 96 \
  "out/rsrc/overworld/task_label_2.png" 48 96 \
  "out/rsrc/overworld/task_label_3.png" 72 96 \
  "out/rsrc/overworld/task_label_4.png" 96 96 \
  "out/rsrc/overworld/windowlabel_work.png" 376 208 \
  "out/rsrc/overworld/windowlabel_get.png" 256 224 \
  "out/rsrc/overworld/windowlabel_check.png" 192 128 \
  "out/rsrc/overworld/windowlabel_machinery.png" 192 144 \
  "out/rsrc/overworld/windowlabel_material.png" 288 224 \
  "out/rsrc/overworld/windowlabel_request.png" 392 192 \
  "out/rsrc/overworld/windowlabel_item.png" 208 48 \
  "out/rsrc/overworld/popup_miss.png" 152 96 \
  "out/rsrc/overworld/popup_findout.png" 80 112 \
  "out/rsrc/overworld/popup_itemget.png" 160 144 \
  "out/rsrc/overworld/requestlabel_work.png" 384 88 \
  "out/rsrc/overworld/requestlabel_finish.png" 416 88 \
  "out/rsrc/overworld/requestlabel_lost.png" 448 88 \
  "out/rsrc/overworld/status/statmeter_machine.png" 0 32 \
  "out/rsrc/overworld/status/statmeter_energy.png" 0 16 \
  "out/rsrc/overworld/status/statmeter_gadget.png" 64 48 \
  "out/rsrc/overworld/status/statmeter_electric.png" 64 16 \
  "out/rsrc/overworld/status/statmeter_electric2.png" 32 64 \
  "out/rsrc/overworld/status/statmeter_chemical.png" 0 48 \
  "out/rsrc/overworld/status/statmeter_chemical2.png" 0 64 \
  "out/rsrc/overworld/status/statmeter_design.png" 64 32 \
  "out/rsrc/overworld/filelabel_item.png" 192 0 \
  "out/rsrc/overworld/filelabel_loan.png" 128 136 \
  "out/rsrc/overworld/filelabel_request.png" 128 128 \
  "out/rsrc/overworld/filelabel_road.png" 152 136 \
  "out/rsrc/overworld/filelabel_save.png" 192 8 \
  "out/rsrc/overworld/filelabel_date.png" 24 136 \
  "out/rsrc/overworld/filelabel_money.png" 72 136 \
  "out/rsrc/overworld/filelabel_time.png" 0 136 \
  "out/rsrc/overworld/filelabel_event.png" 808 144 \
  "out/rsrc/overworld/arealist_reqmarker.png" 384 104

#=====
# build output files
#=====

buildStdGrpPack 28
buildStdSpriteSheet 30
buildStdSpriteSheet 31

#=========================
# lab
#=========================

#=====
# decolorize
#=====

remapPaletteOverwrite "out/rsrc/lab/make_quantity.png" "out/rsrc_raw/grppack/29/pal/016_preview.png"
remapPaletteOverwrite "out/rsrc/lab/make_time.png" "out/rsrc_raw/grppack/29/pal/016_preview.png"
decolorizeImgSet "out/rsrc_raw/grppack/29/pal/016.bin" 4 \
  "out/rsrc/lab/make_quantity.png" \
  "out/rsrc/lab/make_time.png"

decolorizeImgSet "out/rsrc_raw/grppack/29/pal/017.bin" 4 \
  "out/rsrc/lab/success_rate.png"

decolorizeImgSet "out/rsrc_raw/grppack/29/pal/027.bin" 4 \
  "out/rsrc/lab/icon_ride.png" \
  "out/rsrc/lab/icon_equip.png"

decolorizeImgSet "out/rsrc_raw/grppack/29/pal/028.bin" 4 \
  "out/rsrc/lab/status_notmade.png"
  
decolorizeImgSet "out/rsrc_raw/grppack/29/pal/029.bin" 4 \
  "out/rsrc/lab/status_cantmake.png"
  
decolorizeImgSet "out/rsrc_raw/grppack/29/pal/030.bin" 4 \
  "out/rsrc/lab/status_lackstamina.png"
  
decolorizeImgSet "out/rsrc_raw/grppack/29/pal/031.bin" 4 \
  "out/rsrc/lab/status_lackmachinery.png"

decolorizeImgSet "out/rsrc_raw/grppack/29/pal/032.bin" 4 \
  "out/rsrc/lab/status_making.png"

decolorizeImgSet "out/rsrc_raw/grppack/29/pal/033.bin" 4 \
  "out/rsrc/lab/buttonprompt_towarehouse.png" \
  "out/rsrc/lab/buttonprompt_tomachinery.png" \
  "out/rsrc/lab/buttonprompt_tomaterials.png"

#=====
# replace images
#=====

#   "out/rsrc/lab/buttonprompt_towarehouse.png" 512 24 \
#   "out/rsrc/lab/buttonprompt_tomachinery.png" 560 24 \
#   "out/rsrc/lab/buttonprompt_tomaterials.png" 608 24 \
replaceOverImgSet "out/rsrc/grppack/29/grp/000.png" \
  "out/rsrc/lab/success_rate.png" 400 168 \
  "out/rsrc/lab/make_quantity.png" 408 72 \
  "out/rsrc/lab/make_time.png" 456 72 \
  "out/rsrc/lab/status_notmade.png" 512 0 \
  "out/rsrc/lab/status_making.png" 552 0 \
  "out/rsrc/lab/status_cantmake.png" 592 0 \
  "out/rsrc/lab/status_lackmachinery.png" 632 0 \
  "out/rsrc/lab/status_lackstamina.png" 672 0 \
  "out/rsrc/lab/buttonprompt_towarehouse.png" 512 24 \
  "out/rsrc/lab/buttonprompt_tomachinery.png" 568 24 \
  "out/rsrc/lab/buttonprompt_tomaterials.png" 624 24 \
  "out/rsrc/lab/icon_ride.png" 536 40 \
  "out/rsrc/lab/icon_equip.png" 548 40

cp "out/rsrc/lab/sprites/success_rate.txt" "out/rsrc_raw/sprites/35/item21.txt"
cp "out/rsrc/lab/sprites/buttonprompt_towarehouse.txt" "out/rsrc_raw/sprites/35/item29.txt"
cp "out/rsrc/lab/sprites/buttonprompt_tomachinery.txt" "out/rsrc_raw/sprites/35/item30.txt"
cp "out/rsrc/lab/sprites/buttonprompt_tomaterials.txt" "out/rsrc_raw/sprites/35/item31.txt"

#=====
# build output files
#=====

buildStdGrpPack 29
buildStdSpriteSheet 35

#=========================
# load menu
#=========================

# NOTE: depends on previously done graphic operations for font and overworld;
# we're recycling the finished contents for this

# replace font
replaceOverImg_withSrcArea "out/rsrc/grppack/16/grp/005.png" \
  "out/rsrc/grppack/10/grp/000.png" 0 0 768 0 256 156
# replace other resources which may or may not matter
replaceOverImg_withSrcArea "out/rsrc/grppack/16/grp/006.png" \
  "out/rsrc/grppack/28/grp/000.png" 0 0 0 0 256 144
replaceOverImg_withSrcArea "out/rsrc/grppack/16/grp/003.png" \
  "out/rsrc/grppack/28/grp/000.png" 0 0 768 144 72 24

# update relevant sprite definitions
cp "out/rsrc/overworld/sprites/windowlabel_check.txt" "out/rsrc_raw/sprites/17/item124.txt"
cp "out/rsrc/overworld/sprites/filelabel_save.txt" "out/rsrc_raw/sprites/17/item160.txt"
cp "out/rsrc/overworld/sprites/filelabel_loan.txt" "out/rsrc_raw/sprites/17/item163.txt"
cp "out/rsrc/overworld/sprites/filelabel_item.txt" "out/rsrc_raw/sprites/17/item164.txt"
cp "out/rsrc/overworld/sprites/filelabel_road.txt" "out/rsrc_raw/sprites/17/item165.txt"
cp "out/rsrc/overworld/sprites/filelabel_request.txt" "out/rsrc_raw/sprites/17/item166.txt"
cp "out/rsrc/overworld/sprites/filelabel_event.txt" "out/rsrc_raw/sprites/17/item181.txt"

buildStdGrpPack 16
buildStdSpriteSheet 17

#=========================
# title
#=========================

remapPaletteOverwrite "out/rsrc/title/title.png" "out/rsrc_raw/grppack/24/pal/001_preview.png"
decolorizeImgSet "out/rsrc_raw/grppack/24/pal/001.bin" 8 \
  "out/rsrc/title/title.png"

# this is an 8bpp image but the graphic we write to is extracted to 4bpp,
# so do the needed conversion
psx_rawimg_transfmt "out/rsrc/title/title.png" "out/rsrc/title/title_4bpp.png" 8 4

replaceOverImgSet_withSrcArea "out/rsrc/grppack/24/grp/000.png" \
  "out/rsrc/title/title_4bpp.png" 0 0 0 0 320 240 \
  "out/rsrc/title/title_4bpp.png" 512 0 320 0 320 240

buildStdGrpPack 24

#=========================
# credits
#=========================

#=====
# decolorize
#=====

decolorize "out/rsrc/credits.png" "out/rsrc/grppack/1470/pal/000.bin" 4

#=====
# split to component images
#=====

replaceOverImgSet_withSrcArea "out/rsrc/grppack/1470/grp/000.png" \
  "out/rsrc/credits.png" $((0*0x100)) 0 0 $((0*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((1*0x100)) 0 0 $((1*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((2*0x100)) 0 0 $((2*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((3*0x100)) 0 0 $((3*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((4*0x100)) 0 0 $((4*0xF0)) 256 240

replaceOverImgSet_withSrcArea "out/rsrc/grppack/1471/grp/000.png" \
  "out/rsrc/credits.png" $((0*0x100)) 0 0 $((5*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((1*0x100)) 0 0 $((6*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((2*0x100)) 0 0 $((7*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((3*0x100)) 0 0 $((8*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((4*0x100)) 0 0 $((9*0xF0)) 256 240

replaceOverImgSet_withSrcArea "out/rsrc/grppack/1471/grp/001.png" \
  "out/rsrc/credits.png" $((0*0x100)) 0 0 $((10*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((1*0x100)) 0 0 $((11*0xF0)) 256 240 \
  "out/rsrc/credits.png" $((2*0x100)) 0 0 $((12*0xF0)) 256 240

#=====
# build output files
#=====

buildStdGrpPack 1470
buildStdGrpPack 1471

echo "*******************************************************************************"
echo "Building ASM..."
echo "*******************************************************************************"

mkdir -p out/asm

# copy original executables
cp "out/files/SLPS_017.04" "out/asm"

# build  
$ARMIPS asm/SLPS_017.04.asm -temp out/asm/temp.txt -sym out/asm/symbols.sym -sym2 out/asm/symbols.sym2

# copy to output folder
cp "out/asm/SLPS_017.04" "out/files"

echo "*******************************************************************************"
echo "Generating FILELINK..."
echo "*******************************************************************************"

toys_filelink_build "out/rsrc_raw/FILELINK/" "out/files/FILELINK.BIN"

echo "*******************************************************************************"
echo "Building disc..."
echo "*******************************************************************************"

$DISCASTER "toys.dsc"

echo "*******************************************************************************"
echo "Success!"
echo "*******************************************************************************"
