NAME = Kagari
TYPE = APP
TARGET_DIR = .

SRCS = src/App.cpp \
	src/BubbleHelper.cpp \
	src/SpGLView.cpp \
	src/YLayoutUtils.cpp \
	src/YAdaptor.cpp \
	src/YDragger.cpp \
	src/YSlider.cpp \
	src/YTabView.cpp \
	src/YTable.cpp \
	src/YFrame.cpp \
	src/YApplication.cpp \
	src/YBitmapButton.cpp \
	src/YProperty.cpp \
	src/YMessageDeliver.cpp \
	src/YDialogControl.cpp \
	src/YDialogParser.cpp \
	src/YDialogBuilder.cpp \
	src/KagariAbout.cpp \
	src/KagariPreferences.cpp \
	src/KagariPane.cpp \
	src/KagariView.cpp \
	src/KagariMenu.cpp \
	src/KagariInfo.cpp
RSRCS = src/Kagari.rsrc
LIBS = be translation GL GLU $(STDCPPLIBS)

DEVEL_DIRECTORY := $(shell findpaths -r makefile_engine B_FIND_PATH_DEVELOP_DIRECTORY)
include $(DEVEL_DIRECTORY)/etc/makefile-engine

# Make each source visible as an object prerequisite in Shinko's make database.
$(foreach source,$(SRCS),$(eval $(OBJ_DIR)/$(notdir $(source:.cpp=.o)): $(source)))

clean: rmapp
