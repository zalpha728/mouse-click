include("D:/myfile/Qt/mouseClick/mouseClick/build/Desktop_Qt_6_10_2_MinGW_64_bit-Release/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/mouseClick-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "D:/myfile/Qt/mouseClick/mouseClick/build/Desktop_Qt_6_10_2_MinGW_64_bit-Release/mouseClick.exe"
    GENERATE_QT_CONF
)
