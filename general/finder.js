/* All data is embedded in FINDER.html. This works from a local file without fetch. */
(function () {
  'use strict';
  var game = document.getElementById('game');
  var task = document.getElementById('task');
  var query = document.getElementById('query');
  var sort = document.getElementById('sort');
  var only = document.getElementById('only');
  var results = document.getElementById('results');
  var cards = Array.prototype.slice.call(results.querySelectorAll('.result'));
  var status = document.getElementById('status');
  var count = document.getElementById('count');
  var gameNote = document.getElementById('game-note');

  function update() {
    var terms = query.value.trim().toLocaleLowerCase().split(/\s+/).filter(Boolean);
    var selected = game.options[game.selectedIndex];
    if (game.value) {
      gameNote.hidden = false;
      gameNote.textContent = selected.getAttribute('data-basis') + '。' + selected.getAttribute('data-note') + '。パターンの重なり率が高い題材: ' + selected.getAttribute('data-similar') + '。 ';
      var link = document.createElement('a');
      link.href = selected.getAttribute('data-source');
      link.textContent = '対応するラボ・練習を見る';
      gameNote.appendChild(link);
    } else {
      gameNote.hidden = true;
      gameNote.textContent = '';
    }
    var visible = [];
    cards.forEach(function (card) {
      var specificHit = !!game.value && card.getAttribute('data-games').split(' ').indexOf(game.value) !== -1;
      var commonHit = !!game.value && card.getAttribute('data-common') === 'true' && !specificHit;
      var gameHit = !game.value || specificHit || commonHit;
      var taskHit = !task.value || card.getAttribute('data-tasks').split(' ').indexOf(task.value) !== -1;
      var textHit = terms.every(function (term) { return card.getAttribute('data-search').indexOf(term) !== -1; });
      var show = textHit && (!only.checked || (gameHit && taskHit));
      card.hidden = !show;
      var badge = card.querySelector('.match');
      badge.hidden = !(game.value || task.value);
      badge.textContent = specificHit && taskHit && task.value ? '題材・処理に一致' :
        specificHit ? '題材に一致' : commonHit && taskHit && task.value ? '共通・処理に一致' :
        commonHit ? '題材共通' : taskHit && task.value ? '処理に一致' : '参考';
      if (show) {
        visible.push({card: card, score: (specificHit ? 4 : commonHit ? 2 : 0) + (task.value && taskHit ? 6 : 0)});
      }
    });
    visible.sort(function (a, b) {
      var difference = sort.value === 'related' ? b.score - a.score : 0;
      return difference || Number(a.card.getAttribute('data-rank')) - Number(b.card.getAttribute('data-rank'));
    });
    visible.forEach(function (item) { results.appendChild(item.card); });
    count.textContent = visible.length + '件';
    status.textContent = visible.length ? visible.length + '件。項目名からコードと注意点を開けます。' :
      '該当なし。語句を減らすか、「関係する項目だけ」を外してください。';
  }
  [game, task, query, sort, only].forEach(function (element) {
    element.addEventListener(element === query ? 'input' : 'change', update);
  });
  update();
}());
