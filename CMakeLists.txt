cmake_minimum_required(VERSION 2.6 FATAL_ERROR)
project(Mdet)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers by default
# You can set WITH_GEANT4_UIVIS to OFF via the command line or ccmake/cmake-gui
# to build a batch mode only executable
#
option(WITH_GEANT4_UIVIS "Build example with Geant4 UI and Vis drivers" ON)
if(WITH_GEANT4_UIVIS)
  find_package(Geant4 REQUIRED ui_all vis_all)
else()
  find_package(Geant4 REQUIRED)
endif()

#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
# Setup include directory for this project
#
include(${Geant4_USE_FILE})
include_directories(${PROJECT_SOURCE_DIR}/include)

#Setup CRY-----------------------------------
#find_library( CRY NAMES CRY PATHS $ENV{CRYHOME}/lib NO_DEFAULT_PATH )
#set(CRY_INCLUDE_DIRS $ENV{CRYHOME}/src)
#MESSAGE ("Cry setup: " ${CRY_INCLUDE_DIRS} )

#set(CRY_LIBRARIES /home/itep/skobliakov/cry_v1.7/lib/libCRY.a)
#set(CRY_LIBRARIES /home/alion/geant4/M_det/cry_v1.7/lib/libCRY.a)

#Setup CR-----------------------------------

#set(CR_LIBRARIES /home/alion/simulation/git/CRu/lib/libCR.a)

#-----------------------------------------------

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include 
                    ${Geant4_INCLUDE_DIR}
                    ${CRY_INCLUDE_DIRS}
                    )

#include_directories("/home/itep/skobliakov/CRu/src")
#include_directories("/home/alion/simulation/git/ITEPION/CRu/src")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include 
                    ${Geant4_INCLUDE_DIR}
                    ${CRY_INCLUDE_DIRS}
                    )


#include_directories("/home/itep/skobliakov/cry_v1.7/lib")
#include_directories("/home/itep/skobliakov/cry_v1.7/src")

#include_directories("/home/alion/geant4/M_det/cry_v1.7/lib")
#include_directories("/home/alion/geant4/M_det/cry_v1.7/src")


#----------------------------------------------------------------------------
# Locate sources and headers for this project
# NB: headers are included so they will show up in IDEs
#
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 libraries
#

add_executable(Mdet Mdet.cc ${sources} ${headers})
target_link_libraries(Mdet ${Geant4_LIBRARIES})

#target_link_libraries(Mdet /home/itep/skobliakov/CRu/lib/libCR.a)
#target_link_libraries(Mdet /home/alion/simulation/git/ITEPION/CRu/lib/libCR.a)


#----------------------------------------------------------------------------
# Copy all scripts to the build directory, i.e. the directory in which we
# build B4a. This is so that we can run the executable directly because it
# relies on these scripts being in the current working directory.
#

foreach(_script ${MDET_SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_script}
    COPYONLY
    )
endforeach()

#----------------------------------------------------------------------------
# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX
#
install(TARGETS Mdet DESTINATION bin)
