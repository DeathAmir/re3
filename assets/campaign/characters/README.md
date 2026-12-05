# Original character meshes

These meshes are original, low-poly blockout characters for the opening campaign. They are generated from procedural geometry and are not extracted from or derived from Rockstar assets.

Generated characters:
- Elias Venn
- Mara Velez
- Jonah Pike
- Silas Rook

The generator outputs Wavefront OBJ meshes and matching MTL materials. They are source assets for the content pipeline; the current re3 runtime still uses RenderWare model resources, so these OBJ files are not yet loaded directly by the game. The GitHub Actions workflow packages the generated files as a downloadable build artifact.
