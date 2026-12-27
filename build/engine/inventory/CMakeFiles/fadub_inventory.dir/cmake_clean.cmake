file(REMOVE_RECURSE
  "../../lib/libfadub_inventory.a"
  "../../lib/libfadub_inventory.pdb"
)

# Per-language clean rules from dependency scanning.
foreach(lang )
  include(CMakeFiles/fadub_inventory.dir/cmake_clean_${lang}.cmake OPTIONAL)
endforeach()
