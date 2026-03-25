
add_subdirectory(Vendor/MariaDbConnector)


# Set folder on the real imported target (avoid calling set_target_properties on an ALIAS)
if(TARGET MariaDbConnector)
	set_target_properties(MariaDbConnector PROPERTIES FOLDER "VendorApp")
elseif(TARGET MariadbConnector)
	# Fallback: if only the old name exists and it's not an alias, set it.
	# We avoid calling set_target_properties on an ALIAS because CMake will error.
	get_target_property(_m_type MariadbConnector TYPE)
	if(NOT _m_type STREQUAL "ALIAS")
		set_target_properties(MariadbConnector PROPERTIES FOLDER "VendorApp")
	endif()
endif()

