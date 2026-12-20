#ifndef __DP_CHANNEL_H__
#define __DP_CHANNEL_H__

#include "DpDataType.h"
#include "DpMutex.h"
#include "DpBufferPool.h"
#include "DpPortAdapt.h"
#include "DpList.h"

#include "DpPlatform.h"

#define MAX_OUTPUT_PORT_NUM     4
#define DP_MAX_SINGLE_PABUFFER_COUNT    4
#define SUPPOSE_30_FPS    33333

class DpChannel
{
private:
    typedef ListPtr<DpPortAdapt> PortList;

    enum CHANNEL_STATE_ENUM
    {
        STATE_LOCKED,
        STATE_UNLOCKED
    };

public:
    typedef PortList::iterator PortIterator;

    DpChannel();

    ~DpChannel();

    DP_STATUS_ENUM lockChannel();

    DP_STATUS_ENUM unlockChannel();

    DP_STATUS_ENUM setSourcePort(PORT_TYPE_ENUM   type,
                                 DpColorFormat    format,
                                 int32_t          width,
                                 int32_t          height,
                                 int32_t          YPitch,
                                 int32_t          UVPitch,
                                 bool             enHDR,
                                 bool             enDRE,
                                 DpBufferPoolBase *pool,
                                 DP_PROFILE_ENUM  profile = DP_PROFILE_BT601,
                                 DpSecure         isSecure = DP_SECURE_NONE,
                                 bool             doFlush = true);

    DP_STATUS_ENUM addTargetPort(int32_t          portId,
                                 PORT_TYPE_ENUM   type,
                                 DpColorFormat    format,
                                 int32_t          width,
                                 int32_t          height,
                                 int32_t          YPitch,
                                 int32_t          UVPitch,
                                 int32_t          rotation,
                                 bool             doFlip,
                                 uint64_t         pqSessionId,
                                 uint32_t         parPQ,
                                 bool             doDither,
                                 DpBufferPoolBase *pool,
                                 DP_PROFILE_ENUM  profile = DP_PROFILE_BT601,
                                 DpSecure         isSecure = DP_SECURE_NONE,
                                 bool             doFlush = true,
                                 const DpColorMatrix *matrix = NULL,
                                 void*            Enc_cfg = NULL);

    inline DpPortAdapt* getSourcePort();

    inline PortIterator beginOutPort();

    inline PortIterator endOutPort();

    inline uint32_t getOutPortNumber() const;

#if AMY_MODIFY_FOR_MT8195_CAMERA
	inline PortIterator beginOVLPort();
	inline PortIterator endOVLPort();
	inline uint32_t getOVLPortNumber() const;
#endif

    inline DP_STATUS_ENUM setSourceCrop(int32_t portIndex,
                                        int32_t srcXOffset,
                                        int32_t srcYOffset,
                                        int32_t srcCropWidth,
                                        int32_t srcCropHeignt);

    DP_STATUS_ENUM setSourceCrop(int32_t portIndex,
                                 int32_t srcXOffset,
                                 int32_t srcXSubpixel,
                                 int32_t srcYOffset,
                                 int32_t srcYSubpixel,
                                 int32_t srcCropWidth,
                                 int32_t srcCropWidthSubpixel,
                                 int32_t srcCropHeight,
                                 int32_t srcCropHeightSubpixel,
                                 bool    bVerify = false);

    DP_STATUS_ENUM getSourceCrop(int32_t portIndex,
                                 int32_t *pSrcXOffset,
                                 int32_t *pSrcXSubpixel,
                                 int32_t *pSrcYOffset,
                                 int32_t *pSrcYSubpixel,
                                 int32_t *pSrcCropWidth,
                                 int32_t *pSrcCropWidthSubpixel,
                                 int32_t *pSrcCropHeignt,
                                 int32_t *pSrcCropHeigntSubpixel) const;

    DP_STATUS_ENUM setTargetROI(int32_t portIndex,
                                int32_t dstXOffset,
                                int32_t dstYOffset,
                                int32_t dstRoiWidth,
                                int32_t dstRoiHeight,
                                int32_t dstVertPitch);

    DP_STATUS_ENUM getTargetROI(int32_t portIndex,
                                int32_t *pDstXOffset,
                                int32_t *pDstYOffset,
                                int32_t *pDstRoiWidth,
                                int32_t *pDstRoiHeight,
                                int32_t *pDstVertPitch) const;

    // Hole for ISP engine
    DP_STATUS_ENUM setParameter(void    *pPara,
                                int32_t size,
                                uint32_t *pPABuffer = NULL);

    // Hole for ISP engine
    DP_STATUS_ENUM setParameterList(void    **pParaList,
                                    int32_t size,
                                    uint32_t paraNum,
                                    uint32_t *pPABuffer = NULL);

    // Hole for ISP engine
    DP_STATUS_ENUM getParameter(void    *pPara,
                                int32_t *pSize,
                                uint32_t *pPABuffer,
                                uint32_t index) const;

    // Hole for ISP engine for met
    DP_STATUS_ENUM setIsp2MdpParam(void    *pPara,
                                   int32_t size);

    // Hole for ISP engine for met
    DP_STATUS_ENUM getIsp2MdpParam(void    *pPara,
                                   int32_t *pSize) const;

    // Hole for expectedEndTime
    DP_STATUS_ENUM setEndTime(struct timeval *endTime = NULL);

    // Hole for expectedEndTime
    inline struct timeval getEndTime() const;

    inline void setChannelInfo(uint32_t channelInfo);

    inline uint32_t getChannelInfo() const;

    DP_STATUS_ENUM resetChannel();

#if AMY_MODIFY_FOR_MT8195_CAMERA
	DP_STATUS_ENUM addOVLSrcPort(int32_t          portId,
	                            DpColorFormat    format,
	                            int32_t          width,
	                            int32_t          height,
	                            int32_t          YPitch,
	                            int32_t          rotation,
	                            bool             doFlip,
	                            bool             doDither,
	                            DpBufferPoolBase *pool,
	                            DP_PROFILE_ENUM  profile,
	                            DpSecure         isSecure,
	                            bool             doFlush,
	                            const DpColorMatrix *matrix);

	DP_STATUS_ENUM setOVLDstROI(int32_t portIndex,
									int32_t DstXOffset,
									int32_t DstYOffset,
									bool	bVerify);

	DP_STATUS_ENUM getOVLDstROI(int32_t portIndex,
									int32_t *pDstXOffset,
									int32_t *pDstYOffset) const;
#endif

private:
    mutable DpMutex     m_channelMutex;
    CHANNEL_STATE_ENUM  m_currentState;
    DpPortAdapt         *m_pSourcePort;
    PortList            m_outPortList;
#if AMY_MODIFY_FOR_MT8195_CAMERA
	PortList			m_OvlPortList;
#endif
    int32_t             m_srcXOffset[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcXSubpixel[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcYOffset[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcYSubpixel[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcCropWidth[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcCropWidthSubpixel[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcCropHeight[MAX_OUTPUT_PORT_NUM];
    int32_t             m_srcCropHeightSubpixel[MAX_OUTPUT_PORT_NUM];
    void                *m_pExtraPara;
    int32_t             m_paraSize;
    uint32_t            m_paraNum;
    int32_t             m_dstXOffset[MAX_OUTPUT_PORT_NUM];
    int32_t             m_dstYOffset[MAX_OUTPUT_PORT_NUM];
    int32_t             m_dstRoiWidth[MAX_OUTPUT_PORT_NUM];
    int32_t             m_dstRoiHeight[MAX_OUTPUT_PORT_NUM];
    int32_t             m_dstVertPitch[MAX_OUTPUT_PORT_NUM];
#if AMY_MODIFY_FOR_MT8195_CAMERA
	int32_t 			m_ovlXOffset[MDP_OVL_MAX_INPUT_PORT_NUM];
	int32_t 			m_ovlYOffset[MDP_OVL_MAX_INPUT_PORT_NUM];
	int32_t 			m_ovlRoiWidth[MDP_OVL_MAX_INPUT_PORT_NUM];
	int32_t 			m_ovlRoiHeight[MDP_OVL_MAX_INPUT_PORT_NUM];
#endif
    uint32_t            m_channelInfo;
    uint32_t            m_VEncInserted;
    uint32_t            *m_pPABuffer;
    struct timeval      m_endTime;
    void                *m_pIsp2MdpPara;
    int32_t             m_Isp2MdpParaSize;

};


inline DpPortAdapt* DpChannel::getSourcePort()
{
    return m_pSourcePort;
}

inline DpChannel::PortIterator DpChannel::beginOutPort()
{
    return m_outPortList.begin();
}

inline DpChannel::PortIterator DpChannel::endOutPort()
{
    return m_outPortList.end();
}

inline uint32_t DpChannel::getOutPortNumber() const
{
    return m_outPortList.size();
}


#if AMY_MODIFY_FOR_MT8195_CAMERA
inline DpChannel::PortIterator DpChannel::beginOVLPort()
{
    return m_OvlPortList.begin();
}

inline DpChannel::PortIterator DpChannel::endOVLPort()
{
    return m_OvlPortList.end();
}

inline uint32_t DpChannel::getOVLPortNumber() const
{
    return m_OvlPortList.size();
}
#endif

inline DP_STATUS_ENUM DpChannel::setSourceCrop(int32_t portIndex,
                                               int32_t srcXOffset,
                                               int32_t srcYOffset,
                                               int32_t srcCropWidth,
                                               int32_t srcCropHeight)
{
    return setSourceCrop(portIndex, srcXOffset, 0, srcYOffset, 0, srcCropWidth, 0, srcCropHeight, 0, true);
}

inline struct timeval DpChannel::getEndTime() const
{
    return m_endTime;
}

inline void DpChannel::setChannelInfo(uint32_t channelInfo)
{
    m_channelInfo = channelInfo;
}

inline uint32_t DpChannel::getChannelInfo() const
{
    return m_channelInfo | m_VEncInserted;
}

#endif // __DP_CHANNEL_H_
