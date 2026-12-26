// Repository guard rails run by CI. No dependencies.
import { execSync } from 'node:child_process';
import { readFileSync } from 'node:fs';

const files = execSync('git ls-files', { encoding: 'utf8' }).split('\n').filter(Boolean);
const problems = [];

// 1. Franchise terms must not come back into the prototype or the game.
const BANNED = /stranger[ _-]?things|hawkins|upside[ _-]?down|starcourt|demogorgon|vecna|mind[ _-]?flayer|hopper|byers|wheeler|melvald|\bcreel\b|subject eleven/i;
for (const file of files) {
  if (!/^(prototype-web|Game)\//.test(file) || file.endsWith('package-lock.json')) continue;
  readFileSync(file, 'utf8')
    .split('\n')
    .forEach((line, i) => {
      // The old save key is kept only so existing progress can be migrated.
      if (line.includes('stranger_things_3d_save_v1')) return;
      if (BANNED.test(line) || BANNED.test(file)) problems.push(`${file}:${i + 1} franchise term`);
    });
}

// 2. Every asset file must be listed in the provenance register.
const ASSET = /\.(png|jpe?g|gif|webp|svg|tga|exr|hdr|wav|mp3|ogg|flac|mp4|webm|glb|gltf|fbx|obj|blend|uasset|umap|ttf|otf|woff2?|pdf)$/i;
const register = readFileSync('Documentation/ASSET_PROVENANCE.md', 'utf8');
for (const file of files) {
  if (ASSET.test(file) && !register.includes(`\`${file}\``)) {
    problems.push(`${file} is not listed in Documentation/ASSET_PROVENANCE.md`);
  }
}

if (problems.length) {
  console.error(problems.join('\n'));
  process.exit(1);
}
console.log(`Repository checks passed (${files.length} tracked files).`);
