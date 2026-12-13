# Workaround for redundant HTML escaping in Doxygen 1.18.0.

if(NOT EXISTS "${NAVTREE_FILE}")
    message(FATAL_ERROR "Doxygen navtree.js not found")
endif()

file(READ "${NAVTREE_FILE}" content)

set(original_content "${content}")

string(REPLACE
    "ahref.textContent = escapeHtml(text);"
    "ahref.textContent = text;"
    content "${content}"
)

string(REPLACE
    "ahref.textContent = escapeHtml(name);"
    "ahref.textContent = name;"
    content "${content}"
)

if(NOT content STREQUAL original_content)
    file(WRITE "${NAVTREE_FILE}" "${content}")
    message(STATUS "Applied Doxygen navtree HTML escaping fix")
else()
    message(STATUS "Doxygen navtree fix not required or already applied")
endif()