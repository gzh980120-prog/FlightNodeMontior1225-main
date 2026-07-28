#ifndef __FT_CLIENT_HPP__
#define __FT_CLIENT_HPP__


#include "NCU/nc_types.h"
#include "NCN/FileTransfer/FileTransferDefine.h"
#include "NCU/InterHead.h"


#ifdef __USE_NAMESPACE_FILE_TRANSFER__
namespace FILE_TRANSFER
{
#endif


class _FILE_TRANSFER_LIB CFTClient
{
public:
    /* string of stl*/
    typedef std::string string;

    /* parameter vector */
    typedef std::vector<string> ParamVector_t;

    /* mutex, file storage site */
    enum enumFSS
    {
        FSS_REMOTE = 0,     // remote
        FSS_NATIVE = 1,     // native
    };

    /* mutex, file transfer way */
    enum enumFTW
    {
        FTW_FTP = 0,    // ftp
        FTW_HTTP = 1,   // http
    };

protected:
    CFTClient(void);
    virtual ~CFTClient(void);

public:
    // 下载指定文件到 内存/文件, 同步操作
    virtual NCT_int32 Get(const string& stRPath, NCT_int8* pBuff, NCT_uint32 nLen) = 0;
    virtual NCT_int32 Get(const string& stRPath, const string& stNPath) = 0;

    // 上传本地指定的 内存/文件, 同步操作
    virtual NCT_int32 Put(const NCT_int8* pBuff, const NCT_uint32 nLen, const string& stRPath) = 0;
    virtual NCT_int32 Put(const string& stNPath, const string& stRPath) = 0;

    // 断点续传, 不支持文件变化的检验
    virtual NCT_int32 Resume(void) = 0;

    // 移动文件
    virtual NCT_int32 Move(const string& stOld, const string& stNew, const enumFSS stSite) = 0;

    // 复制文件
    virtual NCT_int32 Copy(const string& stFrom, const string& stTo, const enumFSS stSite) = 0;

    // 删除文件
    virtual NCT_int32 Delete(const string& stPath, const enumFSS stSite) = 0;

    // 获取指定文件的大小
    virtual NCT_int64 Size(const string& stPath, const enumFSS stSite) = 0;

    // 停止传输
    virtual NCT_int32 Stop(void) = 0;

    // 清理?
    virtual NCT_int32 Clear(void) = 0;

    // 获取当前操作的进度
    virtual NCT_int32 Progress(void) = 0;

    // 获取错误码对应的含义
    virtual const NCT_byte* Error(const NCT_int32 iError) const = 0;

public:
    /*
    * 1. 当 stType 为 FTT_FTP 时:
    *       stName[0] 为 user name
    *       stName[1] 为 password
    *       stName[2] 为 ip or ip:port
    * 2. 当 stType 为 FTT_HTTP 时:
    *       stName[0] 为 ip or ip:port
    */
    static CFTClient* Instance(const enumFTW stWay, const ParamVector_t& stParam);

    // 释放 Instance 返回的指针
    static NCT_void Destruct(const CFTClient* pstClient);

    // 全局初始化, 每个进程只能调用一次, 成功之后方可使用其他接口
    static NCT_int32 Init(void);
};


#ifdef __USE_NAMESPACE_FILE_TRANSFER__
}
#endif


#endif

