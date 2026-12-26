# Nodes of the engine's graphs

The menus of Kingdom Battle are graphs of small nodes in `.muigraph` files; how a file and a loaded graph look is described in
`external/kingdom-battle-decomp/docs/notes/graphs.md`. `GraphNodes` (`src/snowdrop/graph_nodes.*`) changes what single nodes give and find.

- **Input**: a list of `NodeChange`. A graph is told by how many nodes it has, a node by its place in the file, which is its place in the
  loaded graph too. The program is one known version, so both are fixed.
- **When**: at `graph_nodes_made` the nodes of a graph are there and none has run. Each changed node then gets a copy of its type's method
  table, in which the method that runs a node is the port's: `before`, the game's own, `after`.
- **Shared nodes**: later in the same load the engine swaps each node without a state of its own for one object that all of its type share. At
  `graph_node_shared` a changed node is kept instead, or its table would go with it.
- **Other graphs with as many nodes** are left alone: a change names the method table it expects at its node, and a node of another type stays as
  it is. The channel `graph` of the log says which nodes were changed or left.
- **Pins** are outputs first, then inputs. `set_*` writes an output. An input is shared with other nodes, so `show_number` puts a value of
  its own in front of it for one run of the node.
- **Several changes of one node**, from different parts of the port, run in the order of the list.
- **An output that nothing in the graph uses has no value**: reading its pin is a crash.
- **Text**: a node whose output is a string gets the port's words through the program's own `string_assign`. An input that takes a string or a line of the
  translations can be shown a string of up to 15 letters (`show_text`).
- **Threads**: a graph runs on one thread at a time; what a change keeps between nodes must belong to one graph's run or be harmless.

Only Kingdom Battle uses it. The scripts of Sparks of Hope are of a later kind, `src/sparks_of_hope/script_nodes.*`.
