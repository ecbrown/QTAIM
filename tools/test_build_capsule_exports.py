"""Focused tests for reviewed text export routing and release navigation."""

from __future__ import annotations

import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_capsule_exports as capsule


class CapsuleExportRouteTests(unittest.TestCase):
    def test_safe_nested_article_slug_accepts_routes_and_rejects_bad_segments(self) -> None:
        self.assertTrue(capsule.safe_article_slug("zoo/dirac"))
        self.assertTrue(capsule.safe_article_slug("bo-spine"))
        for slug in ("", "/zoo/dirac", "zoo/dirac/", "zoo//dirac", "../dirac", "zoo/../dirac"):
            with self.subTest(slug=slug):
                self.assertFalse(capsule.safe_article_slug(slug))

    def test_nested_zoo_is_in_release_paths_and_keeps_flat_routes(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            text_root = root / "text"
            (text_root / "bo-spine").mkdir(parents=True)
            (text_root / "bo-spine" / "index.html").write_text(
                "<html><body><main><h1>Bader's atoms</h1></main></body></html>",
                encoding="utf-8",
            )
            zoo_dir = text_root / "zoo" / "dirac"
            (zoo_dir / "data").mkdir(parents=True)
            (zoo_dir / "index.html").write_text(
                "<html><body><main><h1>DIRAC Zoo</h1>"
                '<p>Open the <a href="../../../zoo/dirac/data/cases.txt">plain-text case index</a> '
                'or <a href="../../../zoo/dirac/data/scenes.txt">plain-text scene availability</a>.</p>'
                '<p><a href="../../../zoo/dirac/">Zoo article route</a></p>'
                "</main></body></html>",
                encoding="utf-8",
            )
            case_index = "DIRAC Zoo case index\ncase 001\n"
            scene_index = "DIRAC Zoo scene availability\ncase 001: scene present\n"
            (zoo_dir / "data" / "cases.txt").write_text(case_index, encoding="utf-8")
            (zoo_dir / "data" / "scenes.txt").write_text(scene_index, encoding="utf-8")
            (text_root / "index.html").write_text("<html><body><main>Text edition</main></body></html>", encoding="utf-8")

            site_path = root / "site.json"
            site_path.write_text(json.dumps({
                "url": "https://example.test/QTAIM/",
                "pages": [
                    {"slug": "bo-spine", "title": "Bader's atoms", "review": {"status": "passed", "record": "reviews/bo-spine.md"}},
                    {"slug": "zoo/dirac", "title": "What do DIRAC examples show about AIM topology and basin properties?",
                     "label": "DIRAC program examples", "section": "zoo",
                     "review": {"status": "passed", "record": "reviews/zoo-dirac.md"}},
                ],
                "sections": [
                    {"id": "new", "title": "What’s New in AIM", "lede": "AIM 1.10.0 release notes.",
                     "reading": [{"title": "Basin integration in 1.10.0", "text": "The DIRAC Zoo records basin results.",
                                  "pages": ["zoo/dirac"]}]},
                    {"id": "zoo", "title": "Zoo"},
                ],
            }), encoding="utf-8")

            gemini_root = root / "export" / "gemini"
            gopher_root = root / "export" / "gopher"
            result = capsule.build_exports(text_root, site_path, gemini_root, gopher_root)

            gemini_landing = (gemini_root / "index.gmi").read_text(encoding="utf-8")
            self.assertIn("=> /topics/whats-new.gmi What’s New in AIM", gemini_landing)
            self.assertIn("=> /topics/zoo.gmi DIRAC Zoo", gemini_landing)
            release_menu = (gemini_root / "topics" / "whats-new.gmi").read_text(encoding="utf-8")
            self.assertIn("## Basin integration in 1.10.0", release_menu)
            self.assertIn("=> /articles/zoo/dirac.gmi What do DIRAC examples show", release_menu)
            zoo_menu = (gemini_root / "topics" / "zoo.gmi").read_text(encoding="utf-8")
            self.assertIn("=> /articles/zoo/dirac.gmi What do DIRAC examples show", zoo_menu)
            zoo_article = (gemini_root / "articles" / "zoo" / "dirac.gmi").read_text(encoding="utf-8")
            self.assertIn("https://example.test/QTAIM/zoo/dirac/ Read the illustrated web version", zoo_article)
            self.assertIn("=> /zoo/dirac/data/cases.txt [1] plain-text case index", zoo_article)
            self.assertIn("=> /zoo/dirac/data/scenes.txt [2] plain-text scene availability", zoo_article)
            self.assertEqual((gemini_root / "zoo" / "dirac" / "data" / "cases.txt").read_text(encoding="utf-8"), case_index)
            self.assertEqual((gemini_root / "zoo" / "dirac" / "data" / "scenes.txt").read_text(encoding="utf-8"), scene_index)
            self.assertTrue((gemini_root / "articles" / "bo-spine.gmi").is_file())
            self.assertIn("/articles/bo-spine.gmi", gemini_landing)
            flat_article = (gopher_root / "articles" / "bo-spine.txt").read_text(encoding="utf-8")
            self.assertIn("Illustrated web version: https://example.test/QTAIM/bo-spine/", flat_article)
            self.assertEqual(result["reviewed_articles_exported"], 2)

            gopher_landing = (gopher_root / "gophermap").read_text(encoding="utf-8")
            self.assertIn("1What’s New in AIM\t/topics/whats-new", gopher_landing)
            self.assertIn("1DIRAC Zoo\t/topics/zoo", gopher_landing)
            release_gopher_menu = (gopher_root / "topics" / "whats-new.gophermap").read_text(encoding="utf-8")
            self.assertIn("0DIRAC program examples\t/articles/zoo/dirac.txt", release_gopher_menu)
            self.assertIn("0Plain-text case index\t/zoo/dirac/data/cases.txt", release_gopher_menu)
            self.assertIn("0Plain-text scene availability\t/zoo/dirac/data/scenes.txt", release_gopher_menu)
            self.assertTrue((gopher_root / "articles" / "zoo" / "dirac.txt").is_file())
            self.assertTrue((gopher_root / "articles" / "bo-spine.txt").is_file())


if __name__ == "__main__":
    unittest.main()
