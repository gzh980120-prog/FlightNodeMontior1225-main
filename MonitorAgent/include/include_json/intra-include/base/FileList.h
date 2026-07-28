#pragma once


#include "NCU/BdhCommonTypes.h"


class NCUTIL_API FileNodeCs
{
public:
	FileNodeCs();
	FileNodeCs(bdh_byte* pbFileName );
	~FileNodeCs();
private:
	bdh_byte * m_pbFileName;
	FileNodeCs *m_pstNext;

	friend class FileListCs;
};

typedef FileNodeCs* FileNodeCsPtr;

class NCUTIL_API FileListCs
{
public:
	FileListCs();
	FileListCs(FileListCs &cFileList);
	~FileListCs();

	bdh_byte* GetNextFile();
	bdh_byte HasNextFile();
	bdh_uint32 GetFilesNum();
	bdh_void ResetCurFile();
	bdh_void PrintFiles();
	bdh_void ClearFiles();
	bdh_void SetFilesNum(bdh_uint32 nNum);
	bdh_int32 AddFileNode(bdh_byte* pbFileName);

	FileListCs &operator=(FileListCs &cFileList);
private:
	bdh_uint32 m_nAttachmentsNum;
	FileNodeCsPtr m_pHeadNode;
	FileNodeCsPtr m_pTailNode;
	FileNodeCsPtr m_pCurrentNode;
};

