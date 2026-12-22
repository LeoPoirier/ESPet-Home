// Makes the groups of the web page open and close with a click. Debug starts closed.
const closed = new Set(["Debug"]);

function tidy() {
  const table = document.querySelector("esp-app")?.shadowRoot?.querySelector("esp-entity-table");
  const root = table?.shadowRoot;
  if (!root) return;
  table.show_all = true; // "hidden by default" is meant for Home Assistant, not for this page
  if (!root.querySelector("#drawers")) {
    const style = document.createElement("style");
    style.id = "drawers";
    style.textContent =
      '.tab-header{cursor:pointer}.tab-header::before{content:"\\25BE";margin-right:.5em}' +
      '.tab-header.closed::before{content:"\\25B8"}.tab-header.closed+.tab-container{display:none}';
    root.append(style);
  }
  for (const header of root.querySelectorAll(".tab-header")) {
    const name = header.textContent.trim();
    header.classList.toggle("closed", closed.has(name));
    if (header.dataset.drawer) continue;
    header.dataset.drawer = "1";
    header.addEventListener("click", () => {
      if (!closed.delete(name)) closed.add(name);
      tidy();
    });
  }
}
setInterval(tidy, 400);
