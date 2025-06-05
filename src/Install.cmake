include(GNUInstallDirs)

install(TARGETS Master_AI
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(NOT LINK_DEPS_STATIC)
    set_target_properties(Master_AI PROPERTIES
            INSTALL_RPATH $ORIGIN/../${CMAKE_INSTALL_LIBDIR}
    )

    set_target_properties(
            ImGui-SFML
            sfml-graphics sfml-audio
            PROPERTIES
            INSTALL_RPATH $ORIGIN
    )

    install(TARGETS
            ImGui-SFML
            sfml-graphics sfml-audio
            PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            NAMELINK_SKIP
    )
endif()

install(SCRIPT PostInstall.cmake)

include(CPack)