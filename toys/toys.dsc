IsoPrimaryVolumeDescriptor pDesc
pDesc.systemIdentifier = "PLAYSTATION"
pDesc.volumeIdentifier = ""
pDesc.volumeSetIdentifier = ""
pDesc.publisherIdentifier = "KSS"
pDesc.dataPreparerIdentifier = ""
pDesc.applicationIdentifier = "PLAYSTATION"
pDesc.copyrightFileIdentifier = "KSS"
pDesc.abstractFileIdentifier = ""
pDesc.bibliographicFileIdentifier = ""
pDesc.volumeCreationTime = "1998092215000000$"
pDesc.volumeModificationTime = "0000000000000000\0"
pDesc.volumeExpirationTime = "0000000000000000\0"
pDesc.volumeEffectiveTime = "0000000000000000\0"

IsoFilesystem isoFs
isoFs.setFormat("CDXA")
isoFs.setRawSectorSystemArea("disc/gen/sysarea_raw.bin")
//isoFs.importDirectoryListing("disc/files")
isoFs.importDirectoryListing("out/files")

isoFs.importRawSectorFile("disc/rawfiles/15FPS_O.STR", "15FPS_O.STR")
isoFs.importRawSectorFile("disc/rawfiles/15FPS_D.STR", "15FPS_D.STR")



isoFs.getListedFile("SYSTEM.CNF").xa_flags_isMode2 = 1

isoFs.getListedFile("SLPS_017.04").xa_flags_isMode2 = 1

isoFs.getListedFile("FILELINK.BIN").xa_flags_isMode2 = 1

isoFs.getListedFile("15FPS_O.STR").xa_flags_isInterleaved = 1
isoFs.getListedFile("15FPS_O.STR").xa_fileNumber = 1

isoFs.getListedFile("15FPS_D.STR").xa_flags_isInterleaved = 1
isoFs.getListedFile("15FPS_D.STR").xa_fileNumber = 1

isoFs.getListedFile("3MIN.DMY").xa_flags_isMode2 = 1



isoFs.addPrimaryVolumeDescriptor(pDesc)
isoFs.addDescriptorSetTerminator()
isoFs.addTypeLPathTable()
isoFs.addTypeLPathTableCopy()
isoFs.addTypeMPathTable()
isoFs.addTypeMPathTableCopy()

  isoFs.addDirectoryDescriptor("")
    isoFs.addListedFile("SYSTEM.CNF")
    isoFs.addListedFile("SLPS_017.04")
    isoFs.addListedFile("FILELINK.BIN")
    isoFs.addListedFile("15FPS_O.STR")
    isoFs.addListedFile("15FPS_D.STR")
    isoFs.addListedFile("3MIN.DMY")

CdImage cd

  cd.addTrackStart(1, "MODE2FORM2")
    cd.addModeChange("MODE2FORM1")
    cd.addTrackIndex(1)
    cd.addIsoFilesystem(isoFs)
    cd.addEmptySectors(150)
  cd.addTrackEnd()

// DEBUG
//cd.disableEdcCalculation = 1
//cd.disableEccCalculation = 1

cd.exportBinCue("toys_build")

