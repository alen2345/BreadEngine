#Engine Executable
add_executable(BreadEngine
	BreadEngine.cpp
	BreadEngine.h
	Application.cpp
	Application.h
	Shader.cpp
	Shader.h
	Mesh.cpp
	Mesh.h 
	Transform.h
	Camera.cpp
	Camera.h
	Input.cpp
	Input.h
	Texture.cpp
	Texture.h
	Log.cpp
	Log.h
	Profiler.cpp
	Profiler.h
	Frustum.cpp
	Frustum.h
	Terrain.cpp
	Terrain.h
	Model.cpp
	Model.h
)

#Enable C++20
target_compile_features(BreadEngine PRIVATE cxx_std_20)

#Include Directories
target_include_directories(BreadEngine PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}
	${STB_INCLUDE_DIRS}
	${CGLTF_INCLUDE_DIRS}
)

#Libraries
target_link_libraries(BreadEngine PRIVATE
	SDL3::SDL3
	glm::glm
	glad::glad
	spdlog::spdlog
	imgui::imgui
)

#MSVC COMPILER FLAGS
if(MSVC)
	target_compile_options(BreadEngine PRIVATE /W4 /permissive-)
endif()

#Exe build hold
add_custom_target(CopyShaders ALL
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_CURRENT_SOURCE_DIR}/shaders
		$<TARGET_FILE_DIR:BreadEngine>/shaders
		
	COMMENT "Copying shaders"
)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/textures)
	add_custom_command(TARGET CopyShaders POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory
			${CMAKE_CURRENT_SOURCE_DIR}/textures
			$<TARGET_FILE_DIR:BreadEngine>/textures
	)
endif()

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/models)
	add_custom_command(TARGET CopyShaders POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory
			${CMAKE_CURRENT_SOURCE_DIR}/models
			$<TARGET_FILE_DIR:BreadEngine>/models
	)
endif()
	

add_dependencies(BreadEngine CopyShaders)