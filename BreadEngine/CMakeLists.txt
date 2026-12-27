#Engine Executable
add_executable(BreadEngine
	Core/BreadEngine.cpp
	Core/BreadEngine.h
	Core/Application.cpp
	Core/Application.h

	Shader/Shader.cpp
	Shader/Shader.h

	Mesh/Mesh.cpp
	Mesh/Mesh.h 

	Camera/Camera.cpp
	Camera/Camera.h
	Camera/Frustum.cpp
	Camera/Frustum.h

	Input/Input.cpp
	Input/Input.h

	Texture/Texture.cpp
	Texture/Texture.h

	Debug/Log.cpp
	Debug/Log.h

	Debug/Profiler.cpp
	Debug/Profiler.h

	Scene/Transform.h
	Scene/Terrain.cpp
	Scene/Terrain.h
	Scene/Model.cpp
	Scene/Model.h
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
		${CMAKE_CURRENT_SOURCE_DIR}/Assets/shaders
		$<TARGET_FILE_DIR:BreadEngine>/shaders
	COMMENT "Copying shaders"
)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/Assets/textures)
	add_custom_command(TARGET CopyShaders POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory
			${CMAKE_CURRENT_SOURCE_DIR}/Assets/textures
			$<TARGET_FILE_DIR:BreadEngine>/textures
	)
endif()

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/Assets/models)
	add_custom_command(TARGET CopyShaders POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory
			${CMAKE_CURRENT_SOURCE_DIR}/Assets/models
			$<TARGET_FILE_DIR:BreadEngine>/models
	)
endif()
	

add_dependencies(BreadEngine CopyShaders)