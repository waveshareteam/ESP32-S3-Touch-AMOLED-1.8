"""Check that every project built by the two workflows can use the same board."""
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PRODUCT = json.loads((ROOT / ".github/product.json").read_text(encoding="utf-8"))
EXAMPLES = ROOT / "examples"
FACTORY = EXAMPLES / "factory"
IDF = sorted(p.parent for p in (EXAMPLES / "esp-idf").glob("*/main"))
PROJECTS = IDF + [FACTORY, FACTORY / "original"]


class BoardSelectionTests(unittest.TestCase):
    def test_single_board_for_both_revisions(self):
        board = PRODUCT["board_manager"]["board"]
        self.assertEqual(board, "esp32_s3_touch_amoled_1_8")
        for project in PROJECTS:
            with self.subTest(project=project.name):
                manifest = (project / "main/idf_component.yml").read_text(encoding="utf-8")
                self.assertRegex(manifest, r'(?m)^  waveshare/waveshare_boards: "0\.4\.1"$')
                self.assertNotIn("waveshare/" + board + ":", manifest)
                for doc in ("README.md", "README_ZH.md"):
                    guide = (project / doc).read_text(encoding="utf-8")
                    self.assertIn("idf.py bmgr -b " + board + "\n", guide)

    def test_only_ui_projects_require_lvgl(self):
        ui_projects = {"00_bsp_quickstart", "14_lvgl_demo_v9", "factory", "original"}
        for project in PROJECTS:
            with self.subTest(project=project.name):
                manifest = (project / "main/idf_component.yml").read_text(encoding="utf-8")
                cmake = (project / "CMakeLists.txt").read_text(encoding="utf-8")
                self.assertIn("board/project.cmake", cmake)
                ui = project.name in ui_projects
                self.assertEqual("set(AMOLED_LVGL ON)" in cmake, ui)
                self.assertEqual("esp_lvgl_port:" in manifest, ui)
                self.assertEqual("lvgl/lvgl:" in manifest, ui)
                if ui:
                    self.assertRegex(manifest, r'lvgl/lvgl: "\^?9\.')


if __name__ == "__main__":
    unittest.main()
