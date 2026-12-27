const viewer = document.querySelector('#image-preview');
if (viewer && typeof viewer.showModal === 'function') {
    const title = viewer.querySelector('#image-title');
    const img = viewer.querySelector('img');
    let opener;
    for (const link of document.querySelectorAll('[data-preview]')) {
        link.addEventListener('click', event => {
            if (event.button !== 0 || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
            event.preventDefault();
            opener = link;
            title.textContent = 'VSTi-FX ' + link.dataset.preview;
            img.src = link.href;
            img.alt = link.querySelector('img').alt;
            viewer.showModal();
        });
    }
    viewer.querySelector('button').addEventListener('click', () => viewer.close());
    viewer.addEventListener('click', event => { if (event.target === viewer) viewer.close(); });
    viewer.addEventListener('close', () => opener?.focus());
}
