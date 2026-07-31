include("D:/myfile/Qt/mouseClick/mouseClick/build/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/mouseClick-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "D:/myfile/Qt/mouseClick/mouseClick/build/mouseClick.exe"
    GENERATE_QT_CONF
)
