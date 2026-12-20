#ifndef __SCENE_DETECTION_H__
#define __SCENE_DETECTION_H__

using namespace std;

class DpMutex;

class SceneDetection {
    enum SceneDetectionStatus {
        SCENE_DETECTION_NOT_INIT,
        SCENE_DETECTION_READY,
        SCENE_DETECTION_BUSY,
        SCENE_DETECTION_ERROR
    };
    public:
        static SceneDetection* getInstance();
        static void destroyInstance();
        int RunModel(void * inputData, void * outputData);
        int IsModelReady();
    private:
        static SceneDetection* s_pInstance;
        static void * m_handle;
        static DpMutex s_instMutex;
        DpMutex *m_runMutex;
        //SceneDetectionStatus m_Status;
        void * m_runtime;
        int m_model_ready;
        bool m_running;

        int PrepareModel(char * model);
        SceneDetection();
        ~SceneDetection();

};
#endif  // __SCENE_DETECTION_H__
